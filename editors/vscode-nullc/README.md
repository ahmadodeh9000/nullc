# nullC for VS Code

Language support for [nullC](https://github.com/ahmadodeh9000/nullc): a small, fast, C-like language with strict types and friendly errors.

## Features

- **Syntax highlighting** for `.nc` files
- **Errors as you type:** compiler errors are underlined in the editor and listed in the Problems panel, with the compiler's `help:` hint
- **Run with one click:** the ▶ button in the editor's top right, or `Cmd+Alt+R` (macOS) / `Ctrl+Alt+R` (Windows, Linux)
- **Run with null checks:** from the ▶ button's menu, or `Cmd+Alt+Shift+R` / `Ctrl+Alt+Shift+R`. Runs `nullc run -debug`, so a null pointer stops the program with its file and line instead of a crash
- **Build an executable:** the 🔧 button, or `Cmd+Alt+B` / `Ctrl+Alt+B`
- **Snippets:** type `main`, `fn`, `for`, `while`, `if`, `struct`, `enum`, `import`, `printf` or `malloc`, then press Tab
- **Null-safety snippets:** `orreturn`, `orexit`, `orblock`, `newnn` (malloc that never gives null) and `walk` (loop over a linked list)

## Requirements

nullC must be installed. On macOS or Linux:

```bash
curl -fsSL https://raw.githubusercontent.com/ahmadodeh9000/nullc/master/install.sh | sh
```

On Windows (PowerShell):

```powershell
irm https://raw.githubusercontent.com/ahmadodeh9000/nullc/master/install.ps1 | iex
```

## Settings

| Setting | Default | What it does |
| --- | --- | --- |
| `nullc.path` | `nullc` | The compiler to run. Use a full path if VS Code can't find `nullc`. |
| `nullc.checkOnSave` | `true` | Check files when they are opened or saved. |
| `nullc.checkWhileTyping` | `true` | Also check unsaved changes as you type. |
| `nullc.runArgs` | (empty) | Arguments passed to your program by **Run File**. |
