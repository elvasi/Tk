// Headless TkForge test: mocks the vscode module, uses the real tk driver
// (TK_BIN env, default ../../../build/tk_stage1) for diagnostics.
// Run: node editors/vscode/test/headless.test.js
'use strict';
const assert = require('assert');
const fs = require('fs');
const os = require('os');
const path = require('path');
const Module = require('module');

const tkBin = process.env.TK_BIN || path.resolve(__dirname, '../../../build/tk_stage1');
const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'tkforge-'));
const badFile = path.join(tmp, "bad file's.tk");
const goodFile = path.join(tmp, 'good.tk');
fs.writeFileSync(badFile, 'fn f()->i32 { let x:i32=1 }\nfn main()->i32 { ret 0 }\n');
fs.writeFileSync(goodFile, 'out(1)\n');

const state = {
  config: { tkPath: tkBin },
  commands: {}, terminals: [], errors: [], diagnostics: new Map(),
  openHandler: null, saveHandler: null, disposed: false, active: null, docs: [],
};
class Range { constructor(a,b,c,d){ this.start={line:a,character:b}; this.end={line:c,character:d}; } }
class Diagnostic { constructor(range,message,severity){ this.range=range; this.message=message; this.severity=severity; } }
class CompletionItem { constructor(label,kind){ this.label=label; this.kind=kind; } }
class SnippetString { constructor(value){ this.value=value; } }
class MarkdownString { constructor(value){ this.value=value; } }
class Hover { constructor(contents,range){ this.contents=contents; this.range=range; } }
class DocumentSymbol { constructor(name,detail,kind,range,selectionRange){ Object.assign(this,{name,detail,kind,range,selectionRange}); } }
class Location { constructor(uri,range){ this.uri=uri; this.range=range; } }
function makeDoc(file) {
  const lines = fs.readFileSync(file,'utf8').split('\n');
  return { languageId:'tk', isUntitled:false, fileName:file, uri:'file://'+file,
    lineCount: lines.length,
    lineAt: (j)=>({ text: lines[j], range: new Range(j,0,j,lines[j].length) }),
    getWordRangeAtPosition: (pos)=>{
      const line = lines[pos.line] || '';
      let a = pos.character, b = pos.character;
      while (a > 0 && /[A-Za-z0-9_]/.test(line[a-1])) a--;
      while (b < line.length && /[A-Za-z0-9_]/.test(line[b])) b++;
      return a === b ? null : new Range(pos.line, a, pos.line, b);
    },
    getText: (range)=>lines[range.start.line].slice(range.start.character, range.end.character) };
}
const badDoc = makeDoc(badFile), goodDoc = makeDoc(goodFile);
state.docs = [goodDoc];
const vscodeMock = {
  Range, Diagnostic, DiagnosticSeverity:{ Error:0, Warning:1 },
  CompletionItem, SnippetString, MarkdownString, Hover, DocumentSymbol, Location,
  SymbolKind:{ Function:11, Struct:22, Enum:9, Constant:13, Variable:12 },
  CompletionItemKind:{ Keyword:14, Function:3, TypeParameter:25, Constant:20, Variable:5 },
  window: {
    get activeTextEditor(){ return state.active; },
    showErrorMessage:(m)=>state.errors.push(m),
    get terminals(){ return state.terminals; },
    createTerminal:(name)=>{ const t={name,shown:false,sent:[],show(){this.shown=true;},sendText(s){this.sent.push(s);}}; state.terminals.push(t); return t; },
  },
  workspace: {
    getConfiguration:()=>({ get:(k)=>state.config[k] }),
    onDidOpenTextDocument:(fn)=>{ state.openHandler=fn; return {dispose(){}}; },
    onDidSaveTextDocument:(fn)=>{ state.saveHandler=fn; return {dispose(){}}; },
    textDocuments: state.docs,
  },
  languages: { createDiagnosticCollection:()=>({
    set:(uri,d)=>state.diagnostics.set(uri,d),
    dispose:()=>{ state.disposed=true; },
  }), registerCompletionItemProvider:(lang,provider)=>{ state.completion={lang,provider}; return {dispose(){}}; },
    registerHoverProvider:(lang,provider)=>{ state.hover={lang,provider}; return {dispose(){}}; },
    registerDocumentSymbolProvider:(lang,provider)=>{ state.symbols={lang,provider}; return {dispose(){}}; },
    registerDefinitionProvider:(lang,provider)=>{ state.definition={lang,provider}; return {dispose(){}}; } },
  commands: { registerCommand:(id,fn)=>{ state.commands[id]=fn; return {dispose(){}}; } },
};
const origLoad = Module._load;
Module._load = function(req, ...rest){ if(req==='vscode') return vscodeMock; return origLoad.call(this, req, ...rest); };
const ext = require('../extension.js');
const sleep = (ms)=>new Promise(r=>setTimeout(r,ms));
async function waitDiag(uri, pred){
  for(let i=0;i<100;i++){ const d=state.diagnostics.get(uri); if(d && pred(d)) return d; await sleep(50); }
  throw new Error('diagnostics timeout for '+uri+' got '+JSON.stringify(state.diagnostics.get(uri)));
}
(async()=>{
  // unit: parser + quoting
  assert.deepStrictEqual(ext.parseCheckOutput('TK type error: missing return in\nf\n'),
    [{message:'missing return in f', name:'f'}]);
  assert.strictEqual(ext.shellQuote("/tmp/a'b.tk"), "'/tmp/a'\\''b.tk'");
  console.log('PASS parseCheckOutput + shellQuote');

  const context={subscriptions:[]};
  ext.activate(context);
  assert.deepStrictEqual(Object.keys(state.commands).sort(),
    ['tkforge.build','tkforge.check','tkforge.debug','tkforge.fmt','tkforge.run']);
  assert.ok(state.openHandler && state.saveHandler && context.subscriptions.length>=6);
  console.log('PASS activate registers commands/handlers');

  // already-open good doc checked on activate -> no diagnostics
  const good = await waitDiag(goodDoc.uri, d=>d.length===0);
  assert.strictEqual(good.length,0);
  console.log('PASS clean file diagnostics empty (real tk check)');

  // no editor -> error, no terminal
  state.active=null; state.commands['tkforge.run']();
  assert.ok(state.errors.some(m=>m.includes('open a .tk file')));
  assert.strictEqual(state.terminals.length,0);
  console.log('PASS run with no editor errors cleanly');

  // run/build use configured tkPath and quote spaces/apostrophe
  state.active={document:badDoc};
  state.commands['tkforge.run']();
  state.commands['tkforge.build']();
  assert.strictEqual(state.terminals.length,1);
  assert.ok(state.terminals[0].sent[0].startsWith("'"+tkBin+"' run '"), state.terminals[0].sent[0]);
  assert.ok(state.terminals[0].sent[0].includes("bad file'\\''s.tk"), state.terminals[0].sent[0]);
  assert.ok(state.terminals[0].sent[1].includes(' build '));
  console.log('PASS run/build terminal commands use tkPath + quoting:', state.terminals[0].sent[0]);

  // check command on bad file -> diagnostic anchored to fn f line 0
  state.commands['tkforge.check']();
  const bad = await waitDiag(badDoc.uri, d=>d.length===1);
  assert.ok(bad[0].message.includes('missing return in f'), bad[0].message);
  assert.strictEqual(bad[0].range.start.line,0);
  assert.strictEqual(bad[0].severity,0);
  console.log('PASS check diagnostic from real tk:', bad[0].message);

  // save handler rechecks; open handler too
  state.diagnostics.delete(badDoc.uri); state.saveHandler(badDoc);
  await waitDiag(badDoc.uri, d=>d.length===1);
  state.diagnostics.delete(goodDoc.uri); state.openHandler(goodDoc);
  await waitDiag(goodDoc.uri, d=>d.length===0);
  console.log('PASS open/save handlers');

  // missing tk binary -> warning diagnostic, not silent
  state.config.tkPath='/nonexistent/tk-xyz';
  state.commands['tkforge.check']();
  const warn = await waitDiag(badDoc.uri, d=>d.length===1 && d[0].severity===1);
  assert.ok(warn[0].message.includes('tkforge.tkPath'));
  state.config.tkPath=tkBin;
  console.log('PASS missing tk binary warning');

  // autocomplete: provider registered for tk, keywords/builtins/types present
  assert.strictEqual(state.completion.lang, 'tk');
  const items = state.completion.provider.provideCompletionItems();
  const labels = items.map(i=>i.label);
  for (const want of ['fn','els','elif','whl','out','len','push','i32','str']) {
    assert.ok(labels.includes(want), 'missing completion '+want);
  }
  const outItem = items.find(i=>i.label==='out');
  assert.strictEqual(outItem.kind, 3);
  assert.strictEqual(outItem.insertText.value, 'out($1)');
  assert.ok(items.every(i=>i.detail && i.detail.length>0));
  console.log('PASS autocomplete provider:', items.length, 'items');

  // hover: provider registered, docs for builtins/keywords, null elsewhere
  assert.strictEqual(state.hover.lang, 'tk');
  const hoverDoc = makeDoc(goodFile); // out(1)
  const hov = state.hover.provider.provideHover(hoverDoc, {line:0, character:1});
  assert.ok(hov && hov.contents.value.includes('print each value'), JSON.stringify(hov));
  assert.strictEqual(state.hover.provider.provideHover(hoverDoc, {line:0, character:4}), null);
  assert.ok(ext.hoverText('whl').includes('while loop'));
  assert.strictEqual(ext.hoverText('nosuchword'), null);
  console.log('PASS hover provider');

  // symbols + go-to-definition + file-symbol completion/hover
  const symFile = path.join(tmp,'sym.tk');
  fs.writeFileSync(symFile, 'stc Point { x:i32 }\nfn helper(n:i32)->i32 { ret n }\nfn main()->i32 { out(helper(1))\n ret 0 }\n');
  const symDoc = makeDoc(symFile);
  assert.strictEqual(state.symbols.lang,'tk');
  const syms = state.symbols.provider.provideDocumentSymbols(symDoc);
  assert.deepStrictEqual(syms.map(x=>x.name), ['Point','helper','main']);
  assert.strictEqual(syms[0].kind, 22);
  assert.strictEqual(syms[1].selectionRange.start.line, 1);
  const def = state.definition.provider.provideDefinition(symDoc, {line:2, character:22});
  assert.ok(def && def.range.start.line===1, JSON.stringify(def));
  assert.strictEqual(state.definition.provider.provideDefinition(symDoc, {line:2, character:17}), null);
  const fileItems = state.completion.provider.provideCompletionItems(symDoc);
  assert.ok(fileItems.some(i=>i.label==='helper' && i.detail.includes('this file')));
  const userHover = state.hover.provider.provideHover(symDoc, {line:2, character:22});
  assert.ok(userHover.contents.value.includes('declared on line 2'), userHover.contents.value);
  assert.strictEqual(ext.anchorLine(symDoc,'helper'),1);
  console.log('PASS symbols/definition/file completion/user hover');

  ext.deactivate();
  assert.ok(state.disposed);
  console.log('PASS deactivate');
  console.log('ALL TKFORGE HEADLESS TESTS PASS');
})().catch(e=>{ console.error('FAIL', e); process.exit(1); });
