const vscode = require('vscode');
const { execFile } = require('child_process');

let diagnostics;

function tkPath() {
  return vscode.workspace.getConfiguration('tkforge').get('tkPath') || 'tk';
}

function runInTerminal(command) {
  const editor = vscode.window.activeTextEditor;
  if (!editor) { vscode.window.showErrorMessage('TkForge: open a .tk file first'); return; }
  const terminal = vscode.window.createTerminal('TkForge');
  terminal.show();
  terminal.sendText(command.replace('{file}', '"' + editor.document.fileName + '"'));
}

// Language-server stage 1: run `tk check` and surface its errors as
// editor diagnostics. tk check has no line numbers yet, so errors are
// anchored to the named function when found, else the first line.
function checkDocument(document) {
  if (!document || document.languageId !== 'tk' || document.isUntitled) return;
  execFile(tkPath(), ['check', document.fileName], { timeout: 30000 }, (err, stdout) => {
    const found = [];
    const lines = String(stdout || '').split(/\r?\n/);
    for (let i = 0; i < lines.length; i++) {
      if (!lines[i].startsWith('TK type error:')) continue;
      let message = lines[i].replace('TK type error:', '').trim();
      // Multi-argument out() splits "missing return in" and the name.
      if (message.endsWith(' in') && lines[i + 1]) message += ' ' + lines[i + 1].trim();
      let line = 0;
      const name = message.split(/\s+/).pop();
      for (let j = 0; j < document.lineCount; j++) {
        if (document.lineAt(j).text.includes('fn ' + name)) { line = j; break; }
      }
      const range = document.lineAt(line).range;
      found.push(new vscode.Diagnostic(range, 'Tk: ' + message, vscode.DiagnosticSeverity.Error));
    }
    diagnostics.set(document.uri, found);
  });
}

function activate(context) {
  diagnostics = vscode.languages.createDiagnosticCollection('tkforge');
  context.subscriptions.push(diagnostics);
  context.subscriptions.push(vscode.commands.registerCommand('tkforge.run', () => runInTerminal('tk run {file}')));
  context.subscriptions.push(vscode.commands.registerCommand('tkforge.build', () => runInTerminal('tk build {file}')));
  context.subscriptions.push(vscode.commands.registerCommand('tkforge.check', () => {
    const editor = vscode.window.activeTextEditor;
    if (editor) checkDocument(editor.document);
  }));
  context.subscriptions.push(vscode.workspace.onDidOpenTextDocument(checkDocument));
  context.subscriptions.push(vscode.workspace.onDidSaveTextDocument(checkDocument));
  vscode.workspace.textDocuments.forEach(checkDocument);
}
function deactivate() { if (diagnostics) diagnostics.dispose(); }
module.exports = { activate, deactivate };
