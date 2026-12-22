const vscode = require('vscode');
const { execFile } = require('child_process');

let diagnostics;

// Autocomplete stage 1: static keyword/builtin/type lists. No
// language server yet, so no symbols from the current file.
const COMPLETIONS = [
  ['fn', 'Keyword', 'function declaration'], ['let', 'Keyword', 'immutable binding'],
  ['var', 'Keyword', 'mutable binding'], ['if', 'Keyword', 'conditional'],
  ['els', 'Keyword', 'else branch'], ['elif', 'Keyword', 'else-if branch'],
  ['whl', 'Keyword', 'while loop'], ['for', 'Keyword', 'for loop'],
  ['in', 'Keyword', 'for range'], ['ret', 'Keyword', 'return'],
  ['brk', 'Keyword', 'break'], ['cnt', 'Keyword', 'continue'],
  ['stc', 'Keyword', 'struct declaration'], ['enm', 'Keyword', 'enum declaration'],
  ['mtc', 'Keyword', 'match'], ['use', 'Keyword', 'import module'],
  ['const', 'Keyword', 'constant'], ['true', 'Keyword', 'boolean true'],
  ['false', 'Keyword', 'boolean false'], ['step', 'Keyword', 'for step'],
  ['out', 'Function', 'print value + newline'], ['len', 'Function', 'length'],
  ['push', 'Function', 'append to array'], ['input', 'Function', 'read a line'],
  ['argc', 'Function', 'argument count'], ['argv', 'Function', 'argument by index'],
  ['env', 'Function', 'environment variable'], ['some', 'Function', 'option value'],
  ['none', 'Function', 'empty option'], ['ok', 'Function', 'result value'],
  ['err', 'Function', 'result error'], ['unwrap', 'Function', 'unwrap option/result'],
  ['is_some', 'Function', 'option check'], ['is_none', 'Function', 'option check'],
  ['is_ok', 'Function', 'result check'], ['is_err', 'Function', 'result check'],
  ['arena_reset', 'Function', 'rewind arena allocator'],
  ['i32', 'TypeParameter', '32-bit integer'], ['i64', 'TypeParameter', '64-bit integer'],
  ['f64', 'TypeParameter', '64-bit float'], ['bol', 'TypeParameter', 'boolean'],
  ['str', 'TypeParameter', 'string'], ['array', 'TypeParameter', 'array'],
  ['v0d', 'TypeParameter', 'void'],
];

function completionItems() {
  return COMPLETIONS.map(([label, kind, detail]) => {
    const item = new vscode.CompletionItem(label, vscode.CompletionItemKind[kind]);
    item.detail = detail;
    if (kind === 'Function') item.insertText = new vscode.SnippetString(label + '($1)');
    return item;
  });
}

function tkPath() {
  return vscode.workspace.getConfiguration('tkforge').get('tkPath') || 'tk';
}

// Quote one argument for the integrated terminal shell. POSIX shells use
// single quotes; Windows terminals (PowerShell/cmd) use double quotes.
function shellQuote(value) {
  const text = String(value);
  if (process.platform === 'win32') {
    return '"' + text.replace(/"/g, '\\"') + '"';
  }
  return "'" + text.replace(/'/g, "'\\''") + "'";
}

function runInTerminal(subcommand) {
  const editor = vscode.window.activeTextEditor;
  if (!editor) { vscode.window.showErrorMessage('TkForge: open a .tk file first'); return; }
  const file = editor.document.fileName;
  if (!file.endsWith('.tk')) {
    vscode.window.showErrorMessage('TkForge: current file is not a .tk file');
    return;
  }
  const terminal = vscode.window.createTerminal('TkForge');
  terminal.show();
  terminal.sendText(shellQuote(tkPath()) + ' ' + subcommand + ' ' + shellQuote(file));
}

// Parse `tk check` output into {message, name} entries. Multi-argument
// out() splits "missing return in" and the function name over two lines.
function parseCheckOutput(output) {
  const found = [];
  const lines = String(output || '').split(/\r?\n/);
  for (let i = 0; i < lines.length; i++) {
    if (!lines[i].startsWith('TK type error:')) continue;
    let message = lines[i].replace('TK type error:', '').trim();
    if (message.endsWith(' in') && lines[i + 1]) message += ' ' + lines[i + 1].trim();
    found.push({ message, name: message.split(/\s+/).pop() });
  }
  return found;
}

// Language-server stage 1: run `tk check` and surface its errors as
// editor diagnostics. tk check has no line numbers yet, so errors are
// anchored to the named function when found, else the first line.
function checkDocument(document) {
  if (!document || document.languageId !== 'tk' || document.isUntitled) return;
  if (!document.fileName.endsWith('.tk')) return;
  execFile(tkPath(), ['check', document.fileName], { timeout: 30000 }, (err, stdout, stderr) => {
    if (err && err.code === 'ENOENT') {
      const range = document.lineCount > 0 ? document.lineAt(0).range : new vscode.Range(0, 0, 0, 0);
      diagnostics.set(document.uri, [new vscode.Diagnostic(
        range,
        'TkForge: cannot run "' + tkPath() + '" — set tkforge.tkPath to the tk driver',
        vscode.DiagnosticSeverity.Warning)]);
      return;
    }
    const found = parseCheckOutput(String(stdout || '') + '\n' + String(stderr || '')).map((entry) => {
      let line = 0;
      for (let j = 0; j < document.lineCount; j++) {
        if (document.lineAt(j).text.includes('fn ' + entry.name)) { line = j; break; }
      }
      const range = document.lineCount > 0 ? document.lineAt(line).range : new vscode.Range(0, 0, 0, 0);
      return new vscode.Diagnostic(range, 'Tk: ' + entry.message, vscode.DiagnosticSeverity.Error);
    });
    diagnostics.set(document.uri, found);
  });
}

function activate(context) {
  diagnostics = vscode.languages.createDiagnosticCollection('tkforge');
  context.subscriptions.push(diagnostics);
  context.subscriptions.push(vscode.commands.registerCommand('tkforge.run', () => runInTerminal('run')));
  context.subscriptions.push(vscode.commands.registerCommand('tkforge.build', () => runInTerminal('build')));
  context.subscriptions.push(vscode.commands.registerCommand('tkforge.check', () => {
    const editor = vscode.window.activeTextEditor;
    if (editor) checkDocument(editor.document);
    else vscode.window.showErrorMessage('TkForge: open a .tk file first');
  }));
  context.subscriptions.push(vscode.languages.registerCompletionItemProvider('tk', {
    provideCompletionItems: () => completionItems(),
  }));
  context.subscriptions.push(vscode.workspace.onDidOpenTextDocument(checkDocument));
  context.subscriptions.push(vscode.workspace.onDidSaveTextDocument(checkDocument));
  vscode.workspace.textDocuments.forEach(checkDocument);
}
function deactivate() { if (diagnostics) diagnostics.dispose(); }
module.exports = { activate, deactivate, parseCheckOutput, shellQuote, completionItems, COMPLETIONS };
