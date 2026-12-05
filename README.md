<p align="center">
  <img src="docs/logo.png" width="280" alt="nullC logo">
</p>

<h1 align="center">nullC</h1>

<p align="center">
  A small, fast language that looks like C but catches more of your mistakes.<br>
  Strict types, <code>:=</code> for assignment, friendly error messages, and C speed through LLVM.
</p>

<p align="center">
  <a href="#install">Install</a> ·
  <a href="docs/Learn%20nullC%20in%20an%20Afternoon.pdf">Learn it</a> ·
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

## Use

```bash
nullc run hello.nc          # compile and run
nullc hello.nc -o hello     # build an executable
nullc -check hello.nc       # only check for errors
```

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

[Learn nullC in an Afternoon](docs/Learn%20nullC%20in%20an%20Afternoon.pdf) teaches the whole language in a few hours, with exercises.

## License

MIT. See [LICENSE](LICENSE).