const vscode = require('vscode');
const { execFile } = require('child_process');

let diagnostics;

// Autocomplete stage 1: static keyword/builtin/type lists. No
// file symbols are added by completionItems(document).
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

// Hover: static docs for keywords/builtins/types, plus the
// declaration line for user symbols from the current file.
const HOVER_DOCS = {
  out: 'out(value, ...) — print each value on its own line',
  len: 'len(x) — length of a string or array',
  push: 'push(array, value) — append, returns the array',
  fn: 'fn name(params) — function; script mode infers types',
  whl: 'whl cond — while loop (compact spelling)',
  els: 'els — else branch (compact spelling)',
  elif: 'elif cond — else-if branch',
  ret: 'ret value — return from function / exit code in main',
  brk: 'brk — break out of a loop',
  cnt: 'cnt — continue with the next loop iteration',
  stc: 'stc Name { field:type } — struct declaration',
  enm: 'enm Name { Variant } — enum declaration',
  mtc: 'mtc value { Variant => { } } — match',
  use: 'use "module.tk" — import a module',
  arena_reset: 'arena_reset() — rewind the arena allocator; invalidates live allocations',
};
function hoverText(word) {
  if (HOVER_DOCS[word]) return '**' + word + '**\n\n' + HOVER_DOCS[word];
  const entry = COMPLETIONS.find(([label]) => label === word);
  if (!entry) return null;
  return '**' + word + '** — ' + entry[2];
}
function provideHover(document, position) {
  if (!document || typeof document.getWordRangeAtPosition !== 'function') return null;
  const range = document.getWordRangeAtPosition(position);
  if (!range) return null;
  const word = document.getText(range);
  let text = hoverText(word);
  if (!text) {
    const sym = parseSymbols(documentText(document)).find((x) => x.name === word);
    if (sym) text = '**' + word + '** — ' + sym.detail + ' declared on line ' + (sym.line + 1);
  }
  if (!text) return null;
  return new vscode.Hover(new vscode.MarkdownString(text), range);
}

function completionItems(document) {
  const items = COMPLETIONS.map(([label, kind, detail]) => {
    const item = new vscode.CompletionItem(label, vscode.CompletionItemKind[kind]);
    item.detail = detail;
    if (kind === 'Function') item.insertText = new vscode.SnippetString(label + '($1)');
    return item;
  });
  if (document) {
    for (const sym of parseSymbols(documentText(document))) {
      if (items.some((i) => i.label === sym.name)) continue;
      const kind = sym.kind === 'Struct' || sym.kind === 'Enum' ? 'TypeParameter' : sym.kind;
      const item = new vscode.CompletionItem(sym.name, vscode.CompletionItemKind[kind]);
      item.detail = sym.detail + ' (this file)';
      if (sym.kind === 'Function') item.insertText = new vscode.SnippetString(sym.name + '($1)');
      items.push(item);
    }
  }
  return items;
}


// Symbols stage 1 (no language server process): scan the current
// file for declarations. Regex-based, so declarations inside strings
// or block comments can false-positive; line comments are skipped.
const SYMBOL_PATTERNS = [
  [/^\s*fn\s+([A-Za-z_]\w*)\s*\(/, 'Function', 'function'],
  [/^\s*stc\s+([A-Za-z_]\w*)/, 'Struct', 'struct'],
  [/^\s*enm\s+([A-Za-z_]\w*)/, 'Enum', 'enum'],
  [/^\s*const\s+([A-Za-z_]\w*)/, 'Constant', 'constant'],
  [/^\s*(?:let|var)\s+([A-Za-z_]\w*)/, 'Variable', 'variable'],
];
function parseSymbols(text) {
  const symbols = [];
  String(text || '').split(/\r?\n/).forEach((line, i) => {
    if (line.trimStart().startsWith('//')) return;
    for (const [re, kind, detail] of SYMBOL_PATTERNS) {
      const m = line.match(re);
      if (m) {
        symbols.push({ name: m[1], kind, detail, line: i, character: line.indexOf(m[1]) });
        break;
      }
    }
  });
  return symbols;
}
function documentText(document) {
  try { const t = document.getText(); if (typeof t === 'string' && t) return t; } catch (e) { /* fall through */ }
  const lines = [];
  for (let i = 0; i < document.lineCount; i++) lines.push(document.lineAt(i).text);
  return lines.join('\n');
}
function provideDocumentSymbols(document) {
  return parseSymbols(documentText(document)).map((sym) => {
    const lineRange = document.lineAt(sym.line).range;
    const sel = new vscode.Range(sym.line, sym.character, sym.line, sym.character + sym.name.length);
    return new vscode.DocumentSymbol(sym.name, sym.detail,
      vscode.SymbolKind[sym.kind], lineRange, sel);
  });
}
function provideDefinition(document, position) {
  if (!document || typeof document.getWordRangeAtPosition !== 'function') return null;
  const range = document.getWordRangeAtPosition(position);
  if (!range) return null;
  const word = document.getText(range);
  const sym = parseSymbols(documentText(document)).find((x) => x.name === word);
  if (!sym) return null;
  return new vscode.Location(document.uri,
    new vscode.Range(sym.line, sym.character, sym.line, sym.character + sym.name.length));
}
// Diagnostic anchor: tk check has no line numbers yet, so anchor to
// the declaration of the named symbol, else its first call/use.
function anchorLine(document, name) {
  const sym = parseSymbols(documentText(document)).find((x) => x.name === name);
  if (sym) return sym.line;
  for (let j = 0; j < document.lineCount; j++) {
    if (document.lineAt(j).text.includes(name + '(')) return j;
  }
  return 0;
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
  if (editor.document.isDirty && typeof editor.document.save === 'function') editor.document.save();
  const existing = (vscode.window.terminals || []).find((t) => t.name === 'TkForge');
  const terminal = existing || vscode.window.createTerminal('TkForge');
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

// Diagnostics: run `tk check` and surface its errors in the editor.
// tk check has no line numbers yet, so errors anchor to the named
// symbol's declaration (see anchorLine); a future "line N" in the
// message is honoured when present.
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
      const lineMatch = entry.message.match(/\bline\s+(\d+)\b/);
      const line = lineMatch ? Math.min(Number(lineMatch[1]) - 1, document.lineCount - 1)
        : anchorLine(document, entry.name);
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
  context.subscriptions.push(vscode.commands.registerCommand('tkforge.debug', () => runInTerminal('debug')));
  context.subscriptions.push(vscode.commands.registerCommand('tkforge.fmt', () => runInTerminal('fmt')));
  context.subscriptions.push(vscode.commands.registerCommand('tkforge.check', () => {
    const editor = vscode.window.activeTextEditor;
    if (editor) checkDocument(editor.document);
    else vscode.window.showErrorMessage('TkForge: open a .tk file first');
  }));
  context.subscriptions.push(vscode.languages.registerCompletionItemProvider('tk', {
    provideCompletionItems: (document) => completionItems(document),
  }));
  context.subscriptions.push(vscode.languages.registerHoverProvider('tk', {
    provideHover,
  }));
  context.subscriptions.push(vscode.languages.registerDocumentSymbolProvider('tk', {
    provideDocumentSymbols,
  }));
  context.subscriptions.push(vscode.languages.registerDefinitionProvider('tk', {
    provideDefinition,
  }));
  context.subscriptions.push(vscode.workspace.onDidOpenTextDocument(checkDocument));
  context.subscriptions.push(vscode.workspace.onDidSaveTextDocument(checkDocument));
  vscode.workspace.textDocuments.forEach(checkDocument);
}
function deactivate() { if (diagnostics) diagnostics.dispose(); }
module.exports = { activate, deactivate, parseCheckOutput, shellQuote, completionItems, COMPLETIONS, hoverText, provideHover, HOVER_DOCS, parseSymbols, provideDocumentSymbols, provideDefinition, anchorLine };
