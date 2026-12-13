// nullC for VS Code
//  - checks .nc files with `nullc -check` on open, on save, and while you type,
//    and shows every compiler error in the editor and the Problems panel
//  - "Run File" (play button, Cmd/Ctrl+Alt+R), "Run File with Null Checks" (Cmd/Ctrl+Alt+Shift+R)
//    and "Build Executable" (Cmd/Ctrl+Alt+B)
const vscode = require('vscode');
const { execFile } = require('child_process');
const path = require('path');
const fs = require('fs');
const os = require('os');

// Turn nullc's error output into { file, line, col, length, message } records.
//   file.nc:3:9: error: undeclared variable 'cuont'
//     |
//   3 |   print(cuont);
//     |         ^^^^^
//     = help: did you mean 'count'?
function parseErrors(text) {
  const out = [];
  const lines = text.replace(/\x1b\[[0-9;]*m/g, '').split(/\r?\n/);
  for (let i = 0; i < lines.length; i++) {
    const m = /^(.*?):(\d+):(\d+): error: (.*)$/.exec(lines[i]);
    if (!m) continue;
    const err = { file: m[1], line: +m[2], col: +m[3], length: 1, message: m[4] };
    for (let j = i + 1; j < lines.length && j <= i + 5; j++) {
      if (/^(.*?):(\d+):(\d+): error:/.test(lines[j])) break;
      const carets = /^\s*\|\s*(\^+)\s*$/.exec(lines[j]);
      if (carets) err.length = carets[1].length;
      const help = /^\s*=\s*help:\s*(.*)$/.exec(lines[j]);
      if (help) err.message += '\nhelp: ' + help[1];
    }
    out.push(err);
  }
  return out;
}

// Quote one argument for the integrated terminal's shell.
function quote(arg) {
  if (process.platform === 'win32') return `"${arg}"`;
  return `'${arg.replace(/'/g, `'\\''`)}'`;
}

function activate(context) {
  const diagnostics = vscode.languages.createDiagnosticCollection('nullc');
  context.subscriptions.push(diagnostics);
  const config = () => vscode.workspace.getConfiguration('nullc');
  const compiler = () => config().get('path') || 'nullc';
  let warnedMissing = false;
  const timers = new Map();

  // Run `nullc -check` on `checkPath`; report errors against `doc`.
  // When checking unsaved text, checkPath is a temp copy, so errors in it map back to doc.
  function runCheck(doc, checkPath, cleanup) {
    const file = doc.uri.fsPath;
    const env = Object.assign({}, process.env);
    // a temp copy lives elsewhere, so let imports still resolve from the real folder
    const sep = process.platform === 'win32' ? ';' : ':';
    env.NULLC_PATH = path.dirname(file) + (env.NULLC_PATH ? sep + env.NULLC_PATH : '');

    execFile(compiler(), ['-check', checkPath], { cwd: path.dirname(file), env }, (error, stdout, stderr) => {
      if (cleanup) cleanup();
      if (error && error.code === 'ENOENT') {
        if (!warnedMissing) {
          warnedMissing = true;
          vscode.window.showWarningMessage(
            `nullC: could not find '${compiler()}'. Install nullC, or set "nullc.path" in Settings.`,
            'Open Settings'
          ).then(choice => {
            if (choice) vscode.commands.executeCommand('workbench.action.openSettings', 'nullc.path');
          });
        }
        return;
      }
      const byFile = new Map([[file, []]]);
      for (const e of parseErrors(stderr || '')) {
        let target = path.isAbsolute(e.file) ? e.file : path.resolve(path.dirname(file), e.file);
        if (path.resolve(target) === path.resolve(checkPath)) target = file;
        const range = new vscode.Range(e.line - 1, Math.max(0, e.col - 1), e.line - 1, Math.max(0, e.col - 1) + e.length);
        const d = new vscode.Diagnostic(range, e.message, vscode.DiagnosticSeverity.Error);
        d.source = 'nullc';
        if (!byFile.has(target)) byFile.set(target, []);
        byFile.get(target).push(d);
      }
      for (const [f, list] of byFile) diagnostics.set(vscode.Uri.file(f), list);
    });
  }

  function checkSaved(doc) {
    if (doc.languageId !== 'nullc' || doc.uri.scheme !== 'file') return;
    if (!config().get('checkOnSave')) return;
    runCheck(doc, doc.uri.fsPath, null);
  }

  function checkUnsaved(doc) {
    if (doc.languageId !== 'nullc' || doc.uri.scheme !== 'file') return;
    if (!config().get('checkWhileTyping')) return;
    const key = doc.uri.toString();
    clearTimeout(timers.get(key));
    timers.set(key, setTimeout(() => {
      timers.delete(key);
      if (!doc.isDirty) return;   // saved in the meantime: the save check covers it
      const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'nullc-'));
      const tmp = path.join(dir, path.basename(doc.uri.fsPath));
      fs.writeFileSync(tmp, doc.getText());
      runCheck(doc, tmp, () => fs.rmSync(dir, { recursive: true, force: true }));
    }, 400));
  }

  // Save the file, then run a nullc command for it in a "nullC" terminal.
  async function inTerminal(makeCommand) {
    const editor = vscode.window.activeTextEditor;
    if (!editor || editor.document.languageId !== 'nullc') {
      vscode.window.showInformationMessage('nullC: open a .nc file first.');
      return;
    }
    const doc = editor.document;
    if (doc.isUntitled) {
      vscode.window.showInformationMessage('nullC: save the file first.');
      return;
    }
    if (doc.isDirty) await doc.save();
    const file = doc.uri.fsPath;
    let term = vscode.window.terminals.find(t => t.name === 'nullC');
    if (!term) term = vscode.window.createTerminal({ name: 'nullC', cwd: path.dirname(file) });
    term.show(true);
    const cd = (process.platform === 'win32' ? 'cd /d ' : 'cd ') + quote(path.dirname(file));
    // PowerShell (the Windows default) doesn't know "cd /d", so use Set-Location there
    const shell = (vscode.env.shell || '').toLowerCase();
    const cdCmd = process.platform === 'win32' && !shell.includes('cmd') ? 'Set-Location ' + quote(path.dirname(file)) : cd;
    term.sendText(cdCmd);
    term.sendText(makeCommand(file));
  }

  const call = process.platform === 'win32' && !(vscode.env.shell || '').toLowerCase().includes('cmd') ? '& ' : '';

  context.subscriptions.push(
    vscode.commands.registerCommand('nullc.run', () => inTerminal(file => {
      const args = (config().get('runArgs') || '').trim();
      return `${call}${quote(compiler())} run ${quote(path.basename(file))}${args ? ' ' + args : ''}`;
    })),
    vscode.commands.registerCommand('nullc.runDebug', () => inTerminal(file => {
      const args = (config().get('runArgs') || '').trim();
      return `${call}${quote(compiler())} run -debug ${quote(path.basename(file))}${args ? ' ' + args : ''}`;
    })),
    vscode.commands.registerCommand('nullc.build', () => inTerminal(file => {
      const name = path.basename(file, '.nc') + (process.platform === 'win32' ? '.exe' : '');
      return `${call}${quote(compiler())} ${quote(path.basename(file))} -o ${quote(name)}`;
    })),
    vscode.commands.registerCommand('nullc.check', () => {
      const editor = vscode.window.activeTextEditor;
      if (!editor) return;
      if (editor.document.isDirty) checkUnsaved(editor.document);
      else runCheck(editor.document, editor.document.uri.fsPath, null);
    }),
    vscode.workspace.onDidOpenTextDocument(checkSaved),
    vscode.workspace.onDidSaveTextDocument(checkSaved),
    vscode.workspace.onDidChangeTextDocument(e => checkUnsaved(e.document)),
    vscode.workspace.onDidCloseTextDocument(doc => diagnostics.delete(doc.uri))
  );

  vscode.workspace.textDocuments.forEach(checkSaved);
}

function deactivate() {}

module.exports = { activate, deactivate, parseErrors };
