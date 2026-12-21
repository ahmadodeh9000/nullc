<p align="center">
  <img src="docs/logo.png" width="180" alt="nullC logo">
</p>

<h1 align="center">nullC</h1>

<p align="center">
  A small, fast language that looks like C but catches more of your mistakes.<br>
  Strict types, <code>:=</code> for assignment, friendly error messages, and C speed through LLVM.
</p>

<p align="center">
  <a href="#install">Install</a> ·
  <a href="docs/Learn_nullC_in_an_Afternoon.md">Learn it</a> ·
  <a href="LICENSE">MIT License</a>
</p>

```c
import "std.nc";

i32 main() {
  println("hello, world");
  return 0;
}
```

## Install

**macOS / Linux**

```bash
curl -fsSL https://raw.githubusercontent.com/ahmadodeh9000/nullc/master/install.sh | sh
```

**Windows** (PowerShell)

```powershell
irm https://raw.githubusercontent.com/ahmadodeh9000/nullc/master/install.ps1 | iex
```

The installer also gets clang if you don't have it. Open a new terminal when it finishes.

## Editor support

If you use **VS Code, Cursor, VSCodium or Windsurf**, the installer also adds the nullC extension. You get:

- syntax highlighting
- errors underlined as you type, with the compiler's hint
- a ▶ button to run the file (`Cmd/Ctrl+Alt+R`)
- snippets: type `main`, `fn`, `for` or `struct` and press Tab

Already have nullC? Run the installer again to get the extension. Or install it by hand: download [`editors/nullc.vsix`](editors/nullc.vsix), then in your editor open **Extensions → ⋯ → Install from VSIX…**

To install nullC without the extension, add `NULLC_NO_EDITOR=1`:

```bash
curl -fsSL https://raw.githubusercontent.com/ahmadodeh9000/nullc/master/install.sh | NULLC_NO_EDITOR=1 sh
```

## Use

```bash
nullc run hello.nc          # compile and run
nullc hello.nc -o hello     # build an executable
nullc -check hello.nc       # only check for errors
```

## My Projects in nullC
you can check my minimal window manager that was written in nullC [nwm](https://github.com/ahmadodeh9000/nwm)

## Why nullC

- **Strict types:** `i32`, `u8`, `f64`... no silent conversions, no surprise overflows from mixing types.
- **Errors that help:** every error points at the exact spot and suggests a fix.

  ```text
  hello.nc:4:9: error: undeclared variable 'cout'
    |
  4 |   print(cout);
    |         ^^^^
    = help: did you mean 'count'?
  ```

- **Use any C library directly:** `import "math.h";` just works.
- **Fast:** compiles through LLVM, so programs run as fast as C.

## Learn it

[Learn nullC in an Afternoon](docs/Learn_nullC_in_an_Afternoon.md) teaches the whole language in a few hours, with exercises.

## License

MIT. See [LICENSE](LICENSE).
