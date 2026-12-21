# Learn nullC in an Afternoon

Dec 5, 2026 · @Ahmad

nullC is a small, fast language that looks like C but catches more mistakes for you. If you have written a little Python, JavaScript or C, you can be writing real nullC programs in about three hours. Work through the sections in order, type every example yourself, and try the exercises before you open the answers.

## 1. Getting started

You need two things: the `nullc` compiler and `clang`, which nullC uses to turn your program into a fast native executable. One command installs both.

**Install on macOS or Linux** (in a terminal):

```bash
curl -fsSL https://raw.githubusercontent.com/ahmadodeh9000/nullc/master/install.sh | sh
```

**Install on Windows** (in PowerShell):

```powershell
irm https://raw.githubusercontent.com/ahmadodeh9000/nullc/master/install.ps1 | iex
```

If clang is missing, the installer gets it first. On Windows that means a large one-time download of LLVM-MinGW, which can take several minutes. When it finishes, open a new terminal so it can find `nullc`.

To remove nullC later, download the same script and run it with `uninstall`.

**Your first program**

Make a file called `hello.nc`:

```c
# my first nullC program
i32 main() {
  print("hello, world");
  return 0;
}
```

Run it:

```bash
nullc run hello.nc
```

You should see `hello, world`. Three things to notice: comments start with `#`, every program starts in `main`, and every statement ends with `;`.

**The nullc command**

| Command | What it does |
| --- | --- |
| `nullc run game.nc` | Compile and run straight away |
| `nullc game.nc -o game` | Build an executable called `game` |
| `nullc -check game.nc` | Only look for errors, build nothing |
| `nullc -O0 game.nc -o game` | Build without optimisation (faster to compile) |
| `nullc game.nc -o game -lncurses` | Link a C library |
| `nullc game.nc -o game -I include -DFAST` | Tell imported C headers where to look and what to `#define` |

## 2. Values and variables

A variable is a named box that holds one value. In nullC you write the type, the name, then `:=` and the starting value:

```c
i32 age := 17;
f64 price := 9.99;
u8 letter := 'A';
bool ready := 1;

age := age + 1;     # change it later with := too
print(age);         # 18
```

`:=` means "put this value in the box". `==` means "are these equal?". A single `=` is an error, so you can never mix them up by accident.

**The types**

The number in the name is how many bits the box has. More bits hold bigger numbers. `i` types can be negative, `u` types cannot, `f` types hold decimals.

| Type | Holds | Use it for |
| --- | --- | --- |
| `i32` | about -2.1 billion to 2.1 billion | everyday whole numbers (also called `int`) |
| `i64` | about ±9.2 quintillion | big counts, file sizes, time |
| `u8` | 0 to 255 | bytes and characters (also called `char`) |
| `i8`, `i16`, `u16`, `u32`, `u64` | smaller or unsigned ranges | when you need an exact size |
| `f64` | decimals, about 15 digits | maths, physics, money calculations |
| `f32` | decimals, about 7 digits | graphics and games, where speed beats precision |
| `bool` | 0 or 1 | yes / no answers |

If you are unsure, use `i32` for whole numbers and `f64` for decimals.

**Printing**

`print(x)` prints any number, character code or string on its own line. Characters print as their number code: `print('A')` shows `65`. For anything fancier, use `printf` (section 8).

**Comments**

Everything after `#` on a line is ignored. `//` works too.

**nullC is strict about types**

nullC never quietly converts one type into another. This stops a whole family of bugs that C lets through.

```c
i32 small := 5;
i64 big := 10;
print(small + big);         # error: cannot mix 'i32' and 'i64'
print((i64)small + big);    # fine: the cast says what you mean

u8 b := 300;                # error: 300 does not fit in 'u8'
```

A cast is a type in brackets in front of a value: `(f64)count`. Plain numbers like `5` or `2.5` are flexible: they take the type of whatever they are next to, as long as they fit.

Comparisons such as `a < b` give a `bool`. There are no `true` and `false` keywords yet; write `1` and `0`.

**Operators**

| Kind | Operators |
| --- | --- |
| Maths | `+  -  *  /  %` (`/` on integers drops the remainder: `7 / 2` is `3`) |
| Compare | `==  !=  <  <=  >  >=` |
| Logic | `&&` (and), `\|\|` (or), `!` (not) |
| Bits | `&  \|  ^  ~  <<  >>` |
| Update | `x += 2;  x -= 2;  x *= 2;  x /= 2;  x %= 2;  x++;  x--;` |

**Exercise 2.** Make a program that stores a temperature in Celsius as an `f64` and prints it in Fahrenheit. The formula is F = C × 9 / 5 + 32.

- Answer

  ```c
  i32 main() {
    f64 c := 21.5;
    f64 f := c * 9.0 / 5.0 + 32.0;
    print(f);    # 70.7
    return 0;
  }
  ```

## 3. Decisions and loops

`if` runs code only when a condition is true. `while` and `for` repeat code. That is all the control flow you need.

**if / else**

```c
i32 score := 72;

if (score >= 90) {
  print("A");
} else if (score >= 70) {
  print("B");
} else {
  print("keep going");
}
```

The condition goes in round brackets. If the body is one statement, the curly braces are optional: `if (x < 0) x := -x;`

**while: repeat while something is true**

```c
i32 n := 1;
while (n < 1000) {
  n *= 2;
}
print(n);   # 1024
```

**for: count through a range**

A `for` loop has three parts: start, keep-going test, and step.

```c
for (i32 i := 0; i < 5; i++) {
  print(i);   # 0 1 2 3 4
}
```

**break and continue**

`break` leaves the loop right now. `continue` skips to the next round.

```c
for (i32 i := 0; i < 10; i++) {
  if (i % 2 == 0) continue;   # skip even numbers
  if (i > 6) break;           # stop after 5
  print(i);                   # 1 3 5
}
```

A loop that runs until you `break` out of it is written `while (1) { ... }`.

**Variables live inside their braces.** A variable made inside `{ }` disappears at the closing `}`. The loop counter `i` above only exists inside its loop.

**Exercise 3.** Print the numbers 1 to 30, but print `0` instead of any number that divides by 3.

- Answer

  ```c
  i32 main() {
    for (i32 i := 1; i <= 30; i++) {
      if (i % 3 == 0) print(0);
      else print(i);
    }
    return 0;
  }
  ```

## 4. Functions

A function is a named piece of code you can reuse. You write what it gives back, its name, and what it takes in:

So `i32 square(i32 n)` reads as "square takes an i32 called n and gives back an i32":

```c
import "std.nc";             # brings in printf

i32 square(i32 n) {
  return n * n;
}

f64 average(f64 a, f64 b) {
  return (a + b) / 2.0;
}

void greet(u8* name) {        # void = gives nothing back
  printf("hi %s\n", name);
}

i32 main() {
  print(square(9));           # 81
  print(average(3.0, 4.0));   # 3.5
  greet("Ahmad");             # hi Ahmad
  return 0;
}
```

**Rules worth knowing**

- A function must appear **above** the code that calls it. If you would rather put it lower down, write just its first line with a `;` above the caller. This is called a prototype: `i32 square(i32 n);`
- A function that gives back a value must `return` one on every path. nullC checks this for you and points at the spot you forgot.
- Values are copied into the function. Changing `n` inside `square` does not change anything outside. To let a function change your variable, pass a pointer (section 6).
- Functions can call themselves. This is called recursion:

```c
i64 factorial(i64 n) {
  if (n <= 1) return 1;
  return n * factorial(n - 1);
}
```

**main with arguments**

To read what the user typed after the program name, give `main` two parameters:

```c
import "std.nc";

i32 main(i32 argc, u8** argv) {
  for (i32 i := 1; i < argc; i++) printf("arg %d: %s\n", i, argv[i]);
  return 0;
}
```

Then `nullc run args.nc one two` prints both words.

**Functions as values**

A function can be stored in a variable and handed to another function. Its type is `fn`, then what it gives back, then what it takes in brackets: `fn i32(i32)` reads as "a function that takes an `i32` and gives back an `i32`".

```c
import "std.nc";

i32 twice(i32 x) { return x * 2; }
i32 square(i32 x) { return x * x; }

i32 apply(fn i32(i32) f, i32 v) {   # f is any function that takes an i32 and gives one back
  return f(v);
}

i32 main() {
  fn i32(i32) op := twice;          # a function stored in a variable
  print(op(21));                    # 42
  op := square;
  print(op(5));                     # 25
  print(apply(twice, 8));           # 16
  return 0;
}
```

Use the name without `()` to mean the function itself. The types must match exactly: a `fn i32(i64)` won't take `twice`. Like a pointer, a `fn` value can be empty, `(void*)0`, and calling an empty one crashes. This is how you give C libraries your own functions to call back (section 8).

**Exercise 4.** Write `bool is_prime(i32 n)` and use it to print every prime below 50.

- Answer

  ```c
  bool is_prime(i32 n) {
    if (n < 2) return 0;
    for (i32 d := 2; d * d <= n; d++) {
      if (n % d == 0) return 0;
    }
    return 1;
  }
  
  i32 main() {
    for (i32 i := 2; i < 50; i++) {
      if (is_prime(i)) print(i);
    }
    return 0;
  }
  ```

## 5. Arrays and strings

An array is a row of boxes of the same type, numbered from 0. A string is just an array of `u8` characters that ends with a 0.

**Arrays**

Put the size in square brackets after the name, and the starting values in braces:

```c
i32 scores[4] := {70, 95, 88, 60};

print(scores[1]);        # 95
print(sizeof(scores));   # 16: four boxes of 4 bytes each
scores[3] := 75;         # change one box

i32 counts[10] := {1, 2};       # the rest start at 0
i32 primes[] := {2, 3, 5, 7};   # leave the size out and nullC counts: 4
i32 empty[100];                 # no values: every box starts at 0
```

The first box is `[0]` and the last is `[size - 1]`. nullC does not check the index while your program runs, so reading `scores[4]` gives you garbage or a crash. Loop with `i < size`, never `i <= size`.

A grid is an array of arrays:

```c
u8 board[3][3] := {{'X', 'O', ' '},
                   {' ', 'X', ' '},
                   {'O', ' ', 'X'}};
print(board[1][1]);   # 88, the code for 'X'
```

**Passing an array to a function**

When you pass an array, the function receives the address of its first box (a pointer, written `i32*`). The function does not know the length, so pass that too:

```c
i32 biggest(i32* xs, i32 len) {
  i32 best := xs[0];
  for (i32 i := 1; i < len; i++) {
    if (xs[i] > best) best := xs[i];
  }
  return best;
}

print(biggest(scores, 4));   # 95
```

**Characters**

A character in single quotes is a `u8` number: `'A'` is 65, `'a'` is 97, `'0'` is 48. Special ones are written with a backslash: `'\n'` (new line), `'\t'` (tab), `'\0'` (zero), `'\\'` (backslash).

**Strings**

Text in double quotes is a string, and its type is `u8*`. The characters sit one after another, followed by a 0 that marks the end. You walk a string until you hit that 0:

```c
i32 count_char(u8* s, u8 c) {
  i32 n := 0;
  for (i64 i := 0; s[i] != 0; i++) {
    if (s[i] == c) n++;
  }
  return n;
}

print(count_char("banana", 'a'));   # 3
```

Useful string helpers from `std.nc` (section 8):

| Call | Gives |
| --- | --- |
| `strlen(s)` | number of characters, as a `u64` |
| `str_eq(a, b)` | 1 if the two strings are the same |
| `strcmp(a, b)` | 0 if equal, below 0 if `a` sorts first |
| `println(s)` | prints the text and ends the line |
| `print_str(s)` | prints the text without ending the line |

Compare strings with `str_eq`, never `==`. `==` on two strings only checks whether they sit at the same address.

**Changing text.** Strings in double quotes are read-only. To build or change text, use a `u8` array:

```c
u8 buf[32] := "hi";       # copies h, i and the ending 0
buf[0] := 'H';
print(buf);               # Hi

u8 word[] := "nullC";     # sized for you: 6 boxes
u8* days[] := {"Mon", "Tue", "Wed"};   # an array of strings
```

**Exercise 5.** Write `void shout(u8* s)` that changes every lower-case letter to upper case. Hint: upper case is 32 less than lower case.

- Answer

  ```c
  void shout(u8* s) {
    for (i64 i := 0; s[i] != 0; i++) {
      if (s[i] >= 'a' && s[i] <= 'z') s[i] -= 32;
    }
  }
  
  # use it on an array, not a quoted string:
  u8 buf[32];
  buf[0] := 'h'; buf[1] := 'i'; buf[2] := 0;
  shout(buf);
  print(buf);   # HI
  ```

## 6. Pointers, gently

A pointer is a variable that holds an address: the location of another box in memory. That is the whole idea. Two symbols do all the work:

| Symbol | Read it as | Example |
| --- | --- | --- |
| `&x` | "the address of x" | `i32* p := &x;` |
| `*p` | "the box p points at" | `*p := 5;` changes `x` |

The type `i32*` means "address of an `i32`". A pointer to a pointer is `i32**`.

```c
i32 x := 10;
i32* p := &x;    # p holds where x lives
*p := 99;        # write into that box
print(x);        # 99
```

**Why bother? So functions can change your variables.** Remember that functions get copies. Give them an address instead, and they can reach the original:

```c
void swap(i32* a, i32* b) {
  i32 t := *a;
  *a := *b;
  *b := t;
}

i32 x := 3;
i32 y := 8;
swap(&x, &y);
print(x);   # 8
```

**Pointers and arrays.** An array name used as a value is a pointer to its first box. `p[i]` reads the box `i` steps after `p`, and `p + 1` points at the next box (nullC multiplies by the box size for you).

```c
i32 nums[3];
nums[0] := 10; nums[1] := 20; nums[2] := 30;
i32* p := nums;
p++;
print(*p);   # 20
```

**The heap: memory that outlives a function.** Normal variables vanish when their function returns, and arrays have a fixed size. When you need memory of a size known only while running, ask for it with `malloc` and give it back with `free`:

```c
import "std.nc";

i32 main() {
  i64 n := 1000;
  i32* big := (i32*)malloc(sizeof(i32) * (u64)n);
  if (big == (void*)0) {
    print("out of memory");
    return 1;
  }
  for (i64 i := 0; i < n; i++) big[i] := (i32)i * 2;
  print(big[999]);   # 1998
  free(big);         # give it back when you are done
  return 0;
}
```

`void*` means "an address of anything". It converts to and from any other pointer type. `(void*)0` is the empty address, used to mean "nothing" (C calls it NULL). `sizeof` gives a `u64`, which is why `n` is cast above.

**The three classic pointer mistakes**

1. Using `*p` when `p` is `(void*)0`. Your program crashes.
2. Using memory after you `free` it. You read garbage.
3. Forgetting to `free`. Your program slowly uses more memory.

**Exercise 6.** Write `void min_max(i32* xs, i32 len, i32* lo, i32* hi)` that hands back both the smallest and the largest value through the last two pointers.

- Answer

  ```c
  void min_max(i32* xs, i32 len, i32* lo, i32* hi) {
    *lo := xs[0];
    *hi := xs[0];
    for (i32 i := 1; i < len; i++) {
      if (xs[i] < *lo) *lo := xs[i];
      if (xs[i] > *hi) *hi := xs[i];
    }
  }
  
  # calling it:
  i32 small := 0;
  i32 large := 0;
  min_max(scores, 4, &small, &large);
  ```

## 7. Structs and enums

A struct bundles several values into one new type. An enum gives names to a set of choices.

**Structs**

```c
struct Vec2 {
  f32 x;
  f32 y;
}

struct Enemy {
  Vec2 pos;      # a struct inside a struct
  i32 hp;
}
```

The struct's name is now a type like any other. Reach the parts with `.`:

```c
Enemy e;
e.hp := 30;
e.pos.x := 4.5;

Vec2 a;
a.x := 1.0;
a.y := 2.0;
Vec2 b := a;     # copies both fields
```

**Structs and functions: always by pointer.** nullC passes and returns structs by address, so a big struct is never copied by accident. Through a pointer, use `->` instead of `.`:

```c
void hit(Enemy* e, i32 dmg) {
  e->hp -= dmg;
  if (e->hp < 0) e->hp := 0;
}

hit(&e, 50);
print(e.hp);    # 0
```

`e->hp` is short for `(*e).hp`. To hand back a struct, have the caller pass a pointer to fill in:

```c
void add(Vec2* out, Vec2* a, Vec2* b) {
  out->x := a->x + b->x;
  out->y := a->y + b->y;
}
```

**Arrays of structs, and structs on the heap**

```c
Enemy goblins[3];
for (i32 i := 0; i < 3; i++) goblins[i].hp := 30;

Enemy* boss := (Enemy*)malloc(sizeof(Enemy));
boss->hp := 500;
free(boss);
```

Struct layout matches C exactly, so you can hand nullC structs to C libraries and back.

**Enums**

```c
enum Dir { UP, DOWN, LEFT, RIGHT }    # 0, 1, 2, 3
enum Http { OK := 200, NOT_FOUND := 404 }

Dir facing := LEFT;
if (facing == LEFT) print("walking left");
```

Each name is a whole-number constant. Use enums instead of magic numbers: `state == GAME_OVER` explains itself, `state == 3` does not.

**Exercise 7.** Make a `struct Account { u8* owner; i64 cents; }` and a function `bool withdraw(Account* a, i64 cents)` that refuses (returns 0) if there is not enough money.

- Answer

  ```c
  struct Account {
    u8* owner;
    i64 cents;
  }
  
  bool withdraw(Account* a, i64 cents) {
    if (cents > a->cents) return 0;
    a->cents -= cents;
    return 1;
  }
  
  i32 main() {
    Account acc;
    acc.owner := "Ahmad";
    acc.cents := 5000;
    print(withdraw(&acc, 2000));   # 1
    print(withdraw(&acc, 9000));   # 0
    print(acc.cents);              # 3000
    return 0;
  }
  ```

## 8. Using other files and C libraries

nullC can use any C library directly. That gives you files, maths, time, graphics and games libraries on day one.

**Splitting your own code into files**

`import` reads another nullC file and makes everything in it available:

```c
# shapes.nc
f64 circle_area(f64 r) { return 3.14159 * r * r; }
```

```c
# main.nc
import "shapes.nc";

i32 main() {
  print(circle_area(2.0));
  return 0;
}
```

nullC looks for imports next to the file that imports them, then in the folders listed in the `NULLC_PATH` environment variable, then in the `lib` folder that came with nullc. Each file is only imported once, however many times you ask.

**The standard library: std.nc**

`import "std.nc";` gives you the everyday tools: `printf`, `puts`, `println`, `print_str`, `newline`, `malloc`, `free`, `memcpy`, `memset`, `strlen`, `strcmp`, `str_eq`, `fopen`, `fread`, `fwrite`, `fclose` and `exit`.

**Importing a C header**

Import a `.h` file and nullC reads its functions, structs, enums and macros for you:

```c
import "math.h";
import "stdio.h";

i32 main() {
  f64 r := 2.0;
  printf("area: %.2f\n", M_PI * r * r);   # area: 12.57
  printf("sqrt(2) = %f\n", sqrt(2.0));    # sqrt(2) = 1.414214
  return 0;
}
```

C types appear under their nullC names: `int` becomes `i32`, `long long` becomes `i64`, `double` becomes `f64`, `char*` becomes `u8*`. A C function pointer becomes a `fn` type (section 4), so you can hand C your own functions to call back:

```c
import "std.nc";
import "stdlib.h";

i32 by_value(void* a, void* b) {    # qsort wants a fn i32(void*, void*)
  return *(i32*)a - *(i32*)b;
}

i32 main() {
  i32 nums[] := {4, 1, 5, 2, 3};
  qsort(nums, 5, sizeof(i32), by_value);
  for (i32 i := 0; i < 5; i++) print(nums[i]);   # 1, 2, 3, 4, 5
  return 0;
}
```

**Macros**

C headers are full of `#define`. nullC understands them, including the ones that take arguments:

```c
import "std.nc";
import "errno.h";
import "stdio.h";
import "sys/param.h";                       # has MIN and MAX

i32 main() {
  errno := 0;                               # errno is a macro, and you can assign to it
  FILE* f := fopen("missing.txt", "r");
  if (errno == ENOENT) fprintf(stderr, "no such file\n");
  print(MAX(3, 9));                         # 9: a macro that takes arguments
  i32 buf[MIN(64, 100)];                    # numbers only: worked out while compiling
  return 0;
}
```

Numbers, strings, colours like raylib's `RAYWHITE`, names like `stdout` and `errno`, and macros like `MIN(a, b)` or `offsetof(T, field)` all work. When you pass a variable to a macro, the macro gets the real variable, so one that changes its arguments changes yours, as in C. A macro that uses `return` to leave *your* function (GLib's `g_return_if_fail`) can't work, and nullC says so.

**Structs from C**

C structs keep exactly the layout C gives them, bitfields, packed structs and unions included. C functions that take or return a struct by value are called just like in C: `Vector2 v := Vector2Add(a, b);`. Your own nullC functions still take structs by pointer (section 7).

The only C type nullC has no name for is `long double`, so functions like `sinl` are left out.

**printf in one minute**

`printf` prints text with values slotted in. Each `%` code takes the next value:

| Code | Prints | Give it |
| --- | --- | --- |
| `%d` | whole number | `i32`, `i16`, `i8`, `bool` |
| `%lld` | big whole number | `i64` |
| `%u` / `%llu` | unsigned number | `u32` / `u64` |
| `%f`, `%.2f` | decimal (2 places) | `f64` or `f32` |
| `%s` | text | `u8*` |
| `%c` | one character | a `u8` cast to `i32` |
| `%5d`, `%-8s` | padded to a width | as above |

The `%` code must match the value's type. `%s` with a number crashes your program, so double-check these.

**Libraries outside the C standard**

Tell the linker which library to use with `-l`. If its headers live somewhere unusual, tell nullC where with `-I`, and set any `#define` the header needs with `-D` (the `NULLC_CFLAGS` environment variable works too):

```bash
nullc game.nc -o game -lraylib
nullc game.nc -o game -I/opt/homebrew/include -L/opt/homebrew/lib -lraylib
nullc app.nc -o app -I include -DUSE_GL
```

The first build with a big header takes a moment longer while nullC asks clang about its macros and structs. Later builds reuse the answers.

**Declaring one function by hand**

If you only need one C function, skip the header and write an `extern` line:

```c
extern i32 printf(u8* fmt, ...);    # ... = takes any number of extra values
extern i32 usleep(u32 microseconds);
```

## 9. Reading error messages

nullC errors point at the exact spot and usually tell you the fix. Every message has the same four parts:

```text
game.nc:12:13: error: unexpected '=': use ':=' to assign or '==' to compare
   |
12 |   i32 lives = 3;
   |             ^
   = help: nullC assigns with ':=' and compares with '=='
```

1. **Where:** file, line 12, column 13.
2. **What:** the problem in one sentence.
3. **The line itself**, with `^` under the problem.
4. **help:** what to do about it. Read this line first.

If you get several errors, fix the first one and compile again. Later errors are often caused by the first.

**The errors you will meet most**

| You see | It means | Fix |
| --- | --- | --- |
| `unexpected '='` | You used `=` | Write `:=` to assign, `==` to compare |
| `expected ';'` | A statement has no ending | Add `;` where the `^` points |
| `undeclared variable 'cout'` + `did you mean 'count'?` | A typo, or the variable is out of scope | Use the suggested name, or move the declaration up |
| `type mismatch: cannot mix 'i32' and 'i64'` | Two different types meet | Cast one side: `(i64)x` |
| `literal 300 does not fit in 'u8'` | The number is too big for the type | Use a bigger type, such as `i32` |
| `function 'half' can reach its end without returning a value` | Some path through the function has no `return` | Add a `return` before the `}` |
| `undeclared function 'prnt'` | Typo, or the function is defined lower down | Fix the name, move the function up, or add a prototype |
| `division by zero` | You divided by a literal 0 | Check the maths |
| `pass structs by pointer` | A struct was passed by value | Take `Point* p` and call with `&pt` |
| `the C macro 'X' doesn't work with these arguments` | C itself wouldn't accept these arguments | The help line quotes clang's reason; pass the types the macro expects |
| `cannot find 'shapes.nc'` | The import path is wrong | Check the file name and `NULLC_PATH` |

**When it compiles but behaves wrongly**

These mistakes get past the compiler, so check them first:

- An index past the end of an array.
- Using a pointer after `free`, or a pointer that is `(void*)0`.
- A `printf` code that does not match its value (`%s` given a number).
- Integer division where you wanted decimals: `7 / 2` is `3`, `7.0 / 2.0` is `3.5`.

Add `print` calls to see what your variables hold. It is the fastest way to find a bug.

## 10. Project: a number guessing game

This project uses almost everything above. The computer picks a secret number from 1 to 100, and you guess until you find it.

**Step 1: pick a secret number.** `rand()` gives a random number. `% 100 + 1` squeezes it into 1 to 100. Seeding with the current time with `srand` makes every game different.

**Step 2: read a guess.** `scanf("%d", &n)` reads a number the player types and stores it through the pointer `&n`. It returns 1 on success, so we can catch typing mistakes.

**Step 3: loop until correct**, saying "too low" or "too high" each time, and count the tries.

The whole program, in `guess.nc`:

```c
# guess.nc - guess the secret number
import "stdio.h";
import "stdlib.h";
import "time.h";

i32 read_guess() {
  i32 n := 0;
  printf("Your guess: ");
  if (scanf("%d", &n) != 1) {
    printf("That's not a number. Bye!\n");
    exit(1);
  }
  return n;
}

i32 main() {
  srand((u32)time((void*)0));
  i32 secret := rand() % 100 + 1;
  i32 tries := 0;

  printf("I'm thinking of a number from 1 to 100.\n");
  while (1) {
    i32 g := read_guess();
    tries++;
    if (g < secret) printf("Too low.\n");
    else if (g > secret) printf("Too high.\n");
    else break;
  }
  printf("Got it in %d tries!\n", tries);
  return 0;
}
```

Run it with `nullc run guess.nc`, or build a program you can share with `nullc guess.nc -o guess`.

**Make it yours.** Try one of these:

- Give the player 7 tries, then reveal the number.
- Ask "play again? (1/0)" at the end and loop the whole game.
- Keep the best score in a variable and print it after each round.
- Store every guess in an `i32 history[100]` array and print them at the end.

## 11. Cheat sheet

Everything in this guide on one screen:

```c
# comment                          // also a comment
import "std.nc";                   # nullC file
import "math.h";                   # C header

enum State { MENU, PLAYING, OVER }
enum Http { OK := 200 }

struct Player {
  u8* name;
  i32 hp;
  f32 speed;
}

i32 counter := 0;                  # global variable

i32 add(i32 a, i32 b);             # prototype (body further down)

void heal(Player* p, i32 n) {      # structs go by pointer
  p->hp += n;
}

i32 main(i32 argc, u8** argv) {
  i32 x := 5;                      # declare
  x := x * 2;                      # assign
  i64 big := (i64)x;               # cast
  bool ok := x > 3 && x != 7;      # compare + logic

  i32 nums[] := {4, 8, 15};                    # array
  nums[0] := 16;
  u8* msg := "hello";              # string

  Player me;
  me.hp := 100;
  heal(&me, 5);

  fn i32(i32, i32) op := add;      # a function as a value
  print(op(2, 3));

  i32* p := &x;                    # pointer
  *p := 42;
  i32* heap := (i32*)malloc(sizeof(i32) * 100);
  free(heap);

  if (x > 0) { print(x); } else if (x < 0) { print(-x); } else { print(0); }
  while (x > 0) x--;
  for (i32 i := 0; i < 10; i++) {
    if (i == 2) continue;
    if (i == 8) break;
  }
  printf("%s has %d hp\n", msg, me.hp);
  return 0;
}

i32 add(i32 a, i32 b) { return a + b; }
```

**Coming from C?** The differences that matter:

| C | nullC |
| --- | --- |
| `int x = 5;` | `i32 x := 5;` |
| `#include <math.h>` | `import "math.h";` |
| `NULL`, `true`, `false` | `(void*)0`, `1`, `0` |
| Silent conversions between types | Explicit casts, checked by the compiler |
| Structs passed by value | Structs passed by pointer (C functions still take them by value) |
| `long`, `unsigned char` | `i64`, `u8`: the size is in the name |
| `int (*f)(int) = twice;` | `fn i32(i32) f := twice;` |

**Where to go next**

- Do the four "Make it yours" changes to the guessing game. Each one uses a different section of this guide.
- Read `lib/std.nc` in the [nullC repo](https://github.com/ahmadodeh9000/nullc). It is short, and it shows how nullC talks to C.
- Build something small that you will actually use: a to-do list that saves to a file, a text adventure, or a game with a C graphics library such as raylib.
