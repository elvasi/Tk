const vscode = require('vscode');
function runInTerminal(command) {
  const editor = vscode.window.activeTextEditor;
  if (!editor) { vscode.window.showErrorMessage('TkForge: open a .tk file first'); return; }
  const file = editor.document.fileName;
  const terminal = vscode.window.createTerminal('TkForge');
  terminal.show();
  terminal.sendText(command.replace('{file}', '"' + file + '"'));
}
function activate(context) {
  context.subscriptions.push(vscode.commands.registerCommand('tkforge.run', () => runInTerminal('tk run {file}')));
  context.subscriptions.push(vscode.commands.registerCommand('tkforge.build', () => runInTerminal('tk build {file}')));
}
function deactivate() {}
module.exports = { activate, deactivate };
