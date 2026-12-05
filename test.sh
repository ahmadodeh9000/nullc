#!/bin/sh
# nullc test suite
# usage: ./test.sh        (-v shows every test)

SRC=/tmp/nullc_t.nc
LL=/tmp/nullc_t.ll
BIN=/tmp/nullc_t.bin

${CC:-cc} -Wall -Wextra -o nullc main.c || exit 1
STD="$(pwd)/lib/std.nc"
LIB=/tmp/nullc_lib.nc
printf 'i32 triple(i32 x) { return x * 3; }\nstruct Pair { i32 a; i32 b; }\n' > "$LIB"

pass=0
fail=0

# output: one line per section; failures always shown. ./test.sh -v shows every test.
VERBOSE=0; [ "$1" = "-v" ] && VERBOSE=1
sec=""; sp=0; sf=0
flush() {
  [ -z "$sec" ] && return
  if [ $sf -eq 0 ]; then echo "ok    $sec ($sp)"; else echo "FAIL  $sec ($sp ok, $sf failed)"; fi
}
section() { flush; sec="$1"; sp=0; sf=0; [ $VERBOSE -eq 1 ] && echo "== $1 =="; }
ok()  { [ $VERBOSE -eq 1 ] && echo "  ok:   $1"; pass=$((pass + 1)); sp=$((sp + 1)); }
bad() { echo "  FAIL: $1"; fail=$((fail + 1)); sf=$((sf + 1)); }

# compile $SRC with nullc to LLVM IR, build it with clang -O2, run it natively.
# perl's alarm stops runaway programs after 5 seconds.
run() {
  ./nullc -emit-llvm "$SRC" > "$LL" 2>/dev/null || return 1
  if ! err=$(clang -O2 -w "$LL" -o "$BIN" 2>&1); then
    echo "[clang error: $(echo "$err" | grep error | head -1)]"
    return 0
  fi
  perl -e 'alarm 5; exec @ARGV' "$BIN"
  return 0
}

# ---- writers: put the test source into $SRC ----
wrap_expr() { printf 'int main() { print(%s); }\n' "$1" > "$SRC"; }
wrap_body() { printf 'int main() {\n%s\n}\n' "$1" > "$SRC"; }
wrap_raw()  { printf '%s\n' "$1" > "$SRC"; }

# ---- core checks (use whatever is already in $SRC) ----
_check_out() {   # _check_out label expected
  got=$(run) || { bad "$1 (nullc rejected it)"; return; }
  if [ "$got" = "$2" ]; then ok "$1"; else bad "$1 (got '$got', want '$2')"; fi
}
_check_err() {   # _check_err label
  if ./nullc "$SRC" > /dev/null 2>&1; then bad "$1 (should error)"
  else ok "$1 (error)"; fi
}
_check_msg() {   # _check_msg label text
  if err=$(./nullc "$SRC" 2>&1 > /dev/null); then
    bad "$1 (should error)"
  else
    case "$err" in
      *"$2"*) ok "$1 (error: $2)" ;;
      *)      bad "$1 (got error '$err', want '$2')" ;;
    esac
  fi
}

# expression tests: wrapped as  int main() { print(EXPR); }
check()          { wrap_expr "$1"; _check_out "$1" "$2"; }
check_err()      { wrap_expr "$1"; _check_err "$1"; }

# statement tests: wrapped as  int main() { STATEMENTS }
check_prog()     { wrap_body "$1"; _check_out "prog: $1" "$2"; }
check_err_prog() { wrap_body "$1"; _check_err "prog: $1"; }
check_err_msg()  { wrap_body "$1"; _check_msg "prog: $1" "$2"; }

# whole-program tests: used as-is (for multiple functions)
check_raw()      { wrap_raw "$1"; _check_out "raw: $1" "$2"; }
check_err_raw()  { wrap_raw "$1"; _check_msg "raw: $1" "$2"; }

section "add / sub"
check "60 + 7" 67
check "2 + 3 + 1" 6
check "1 + 2 + 3 + 4" 10
check "10 - 3 - 2" 5
check "10 - 3 + 2" 9

section "mul / div / mod, precedence"
check "5 + 10 * 4" 45
check "1 + 2 * 3" 7
check "2 * 3 + 4 * 5" 26
check "10 - 2 * 3" 4
check "2 * 3 * 4" 24
check "7 / 2" 3
check "8 / 2 / 2" 2
check "8 / 2 * 4" 16
check "10 - 6 / 2" 7
check "7 % 3" 1
check "10 - 7 % 4" 7
check "-7 % 3" -1
check "2 * 7 % 4" 2
check "7 % 4 * 3" 9

section "parentheses"
check "(1 + 4) * (12 / 4)" 15
check "(1 + 2) * 3" 9
check "2 * (3 + 4)" 14
check "((2))" 2
check "1 + (2 * (3 + 4))" 15
check "10 - (3 - 2)" 9

section "unary minus"
check "-5" -5
check "3 * -2" -6
check "-(2 + 3)" -5
check "- - 4" 4
check "-2 + 3" 1
check "1 - -2" 3

section "expression errors"
check_err "(1 + 2"
check_err "1 + 2)"
check_err "-"
check_err "()"
check_err "1 2"
check_err "1 + "
check_err "+ 1"

section "statements"
check_prog "print(1 + 2); print(6 * 7);" "3
42"
check_prog "print(1 + 2);
print(6 * 7);
print(-(10 % 3));" "3
42
-1"
check_prog "" ""
check_err_prog "print(1)"
check_err_prog "print 1;"
check_err_prog "1;"
check_prog "print(1);;" 1
check_err_msg "x;" "undeclared variable 'x'"
check_err_msg "1;" "expected a statement"
check_err_msg "print(1) @" "unexpected '@'"

section "declarations"
check_prog "int x := 5; print(x);" 5
check_prog "int a := 6; int b := 7; print(a * b);" 42
check_prog "int my_var2 := 3; print(-my_var2 * 2);" -6
check_prog "int _t := 4; print(_t);" 4
check_prog "int a := 1; int b := 2; int c := 3; print(c); print(a);" "3
1"
check_prog "int a := 2; print(a + a * a);" 6
check_prog "int a := 5; int b := a * 2; print(b);" 10
check_prog "int ab := 1; int a := 2; print(ab);" 1
check_err_msg "print(y);" "undeclared variable 'y'"
check_err_msg "int x := 1; int x := 2;" "redeclared"
check_err_msg "int x := x + 1;" "undeclared variable 'x'"
check_err_msg "int := 5;" "expected a variable name"
check_err_msg "int x 5;" "expected ';'"
check_err_prog "int x := 5"

section "assignment"
check_prog "int x := 1; x := x + 1; print(x);" 2
check_prog "int a := 6;
int b := 7;
print(a * b);
a := a + 1;
print(a);" "42
7"
check_prog "int x := 5; x := -x; print(x);" -5
check_prog "int a := 10; int b := a; a := 1; print(b); print(a);" "10
1"
check_prog "int x := 1; x := 2; x := 3; print(x);" 3
check_err_msg "y := 3;" "undeclared variable 'y'"
check_err_msg "int x := 1; x 2;" "expected ':='"
check_err_prog "int x := 1; x := 2"

section "comparisons"
check "1 < 2" 1
check "2 < 1" 0
check "2 < 2" 0
check "2 <= 2" 1
check "3 <= 2" 0
check "3 > 2" 1
check "2 > 2" 0
check "2 >= 2" 1
check "1 >= 2" 0
check "2 == 2" 1
check "2 == 3" 0
check "2 != 3" 1
check "2 != 2" 0
check "-1 < 0" 1
check "1 + 2 < 4" 1
check "1 + 2 == 3" 1
check "1 < 2 == 1" 1
check "(i32)(1 < 2) + (i32)(3 < 4)" 2
check_err "(1 < 2) + (3 < 4)"
check "1 < 2 + 3" 1
check "3 == 1 + 2" 1
check_prog "int x := 5; print(x >= 5); print(x != 5);" "1
0"
check_err "1 <"
check_err "< 1"
check_err "1 ! 2"

section "blocks"
check_prog "{ print(1); print(2); }" "1
2"
check_prog "{ }" ""
check_prog "{ { print(3); } }" 3
check_prog "int x := 1; { x := x + 1; print(x); } print(x);" "2
2"
check_prog "{ int y := 5; print(y); }" 5
check_err_msg "{ print(1);" "expected '}'"
check_err_msg "print(1); }" "expected a type"

section "if / else"
check_prog "if (1) print(1);" 1
check_prog "if (0) print(1);" ""
check_prog "if (1) print(1); else print(2);" 1
check_prog "if (0) print(1); else print(2);" 2
check_prog "int x := 5; if (x > 3) { print(1); print(2); }" "1
2"
check_prog "int x := 5; if (x == 1) print(1); else if (x == 5) print(5); else print(0);" 5
check_prog "if (1) if (0) print(1); else print(2);" 2
check_prog "if (1) { if (1) print(1); } if (1) print(2);" "1
2"
check_prog "int x := 0; if (1) x := 7; print(x);" 7
check_err_msg "if 1 print(1);" "expected '('"
check_err_msg "if (1 print(1);" "expected ')'"
check_err_prog "else print(1);"

section "while"
check_prog "int i := 1; int sum := 0; while (i <= 10) { sum := sum + i; i := i + 1; } print(sum);" 55
check_prog "while (0) print(1);" ""
check_prog "int i := 3; while (i > 0) { print(i); i := i - 1; }" "3
2
1"
check_prog "int n := 5; int f := 1; while (n > 1) { f := f * n; n := n - 1; } print(f);" 120
check_prog "int i := 0; int c := 0; while (i < 3) { int j := 0; while (j < 3) { c := c + 1; j := j + 1; } i := i + 1; } print(c);" 9
check_prog "int i := 0; int s := 0; while (i < 10) { if (i % 2 == 0) s := s + i; i := i + 1; } print(s);" 20
check_err_msg "while 1 print(1);" "expected '('"

section "logical"
check "!0" 1
check "!5" 0
check "!!7" 1
check "(i32)!1 + 1" 1
check "!(1 + 1)" 0
check "1 && 1" 1
check "1 && 0" 0
check "0 && 1" 0
check "5 && 3" 1
check "0 || 0" 0
check "0 || 7" 1
check "1 || 0 && 0" 1
check "0 && 1 || 1" 1
check "1 < 2 && 2 < 3" 1
check "1 != 1 || 2 == 2" 1
check_prog "int i := 0; while (i < 10 && i != 5) i := i + 1; print(i);" 5
check_prog "int x := 3; if (!(x == 3)) print(1); else print(2);" 2
check_err "1 &&"

section "functions"
check_raw "int main() { print(42); }" 42
check_raw "int main() { int x := 3; int y := 4; print(x * y); }" 12
check_raw "int main() { int a := 1; int b := 2; int c := 3; int d := 4; int e := 5; print(a + b + c + d + e); }" 15
check_raw "void helper() { print(1); } int main() { print(2); }" 2
check_raw "int main() { print(2); } void helper() { print(1); }" 2
check_raw "void f() { int a := 9; } int main() { int a := 5; print(a); }" 5
check_err_raw "print(1);" "expected a type"
check_err_raw "int main() print(1);" "expected '{'"
check_err_raw "int () { }" "expected a function or variable name"
check_err_raw "int main { }" "expected '('"

section "calls and return"
check_raw "int five() { return 5; } int main() { print(five()); }" 5
check_raw "int two() { return 2; } int main() { print(two() + two() * 3); }" 8
check_raw "void f() { print(7); } int main() { f(); f(); }" "7
7"
check_raw "int main() { return 1; print(2); }" ""
check_raw "int f() { if (1) return 1; return 2; } int main() { print(f()); }" 1
check_raw "int g() { int x := 10; return x * 2; } int main() { int x := 1; print(g() + x); }" 21
check_raw "int a() { return 3; } int b() { return a() + 1; } int main() { print(b()); }" 4
check_raw "int five(); int main() { print(1 + five()); } int five() { return 5; }" 6

section "parameters"
check_raw "int add(int a, int b) { return a + b; } int main() { print(add(2, 3)); }" 5
check_raw "int sub(int a, int b) { return a - b; } int main() { print(sub(10, 3)); }" 7
check_raw "int f(int a, int b, int c) { return a * 100 + b * 10 + c; } int main() { print(f(1, 2, 3)); }" 123
check_raw "int add(int a, int b) { return a + b; } int main() { print(add(add(1, 2), add(3, 4))); }" 10
check_raw "int inc(int x) { x := x + 1; return x; } int main() { int y := 5; print(inc(y)); print(y); }" "6
5"
check_raw "int sq(int x) { int r := x * x; return r; } int main() { print(sq(7)); }" 49
check_raw "void p(int a) { print(a); } int main() { p(4); p(9); }" "4
9"
check_err_raw "int f(int a, int a) { } int main() { }" "redeclared"
check_err_raw "int f(int a b) { } int main() { }" "expected ')'"
check_err_raw "int f(a) { } int main() { }" "unknown type 'a'"

section "milestone: fib"
check_raw "int fib(int n) { if (n < 2) return n; return fib(n - 1) + fib(n - 2); } int main() { int i := 0; while (i < 10) { print(fib(i)); i := i + 1; } }" "0
1
1
2
3
5
8
13
21
34"

section "bitwise"
check "6 & 3" 2
check "6 | 3" 7
check "6 ^ 3" 5
check "~0" -1
check "~5" -6
check "1 << 4" 16
check "256 >> 4" 16
check "-16 >> 2" -4
check "1 + 1 << 2" 8
check "1 << 2 + 1" 8
check "6 & 3 == 2" 1
check "5 & 3 | 8" 9
check "1 | 2 ^ 3" 1
check "!0 & 1" 1
check_prog "int x := 7; if (x & 1) print(1); else print(0);" 1
check_prog "int flags := 0; flags := flags | 4; flags := flags | 1; print(flags); flags := flags & ~4; print(flags);" "5
1"
check_err "1 <<"
check_err "~"

section "globals"
check_raw "int g := 5; int main() { print(g); }" 5
check_raw "int g; int main() { print(g); }" 0
check_raw "int g := -3; int main() { print(g); }" -3
check_raw "int a := 1; int b := 2; int main() { a := a + b; print(a); print(b); }" "3
2"
check_raw "int c := 0; int inc() { c := c + 1; return c; } int main() { inc(); inc(); print(inc()); }" 3
check_raw "int x := 1; int main() { int x := 2; print(x); }" 2
check_raw "int x := 1; int f() { return x; } int main() { int x := 9; print(f()); }" 1
check_raw "int n := 10; int fib(int k) { if (k < 2) return k; return fib(k - 1) + fib(k - 2); } int main() { print(fib(n)); }" 55
check_err_raw "int g := 1; int g := 2; int main() { }" "redeclared"
check_err_raw "int g := 1 + 2; int main() { }" "constant"
check_err_raw "int main() { print(g); } int g := 1;" "undeclared variable 'g'"
check_err_raw "int g := 1 int main() { }" "expected ';'"

section "pointers"
check_prog "int x := 5; int* p := &x; print(*p);" 5
check_prog "int x := 5; int* p := &x; x := 9; print(*p);" 9
check_prog "int x := 5; int* p := &x; int** pp := &p; print(**pp);" 5
check_prog "int x := 3; print(*&x);" 3
check_prog "int x := 5; int* p := &x; print(*p + *p);" 10
check_raw "int g := 4; int main() { int* p := &g; print(*p); }" 4
check_raw "int get(int* p) { return *p; } int main() { int x := 42; print(get(&x)); }" 42
check_err_msg "int x := 5; print(*x);" "dereference"
check_err_msg "print(&5);" "address"
check_err_msg "int x := 1; print(&(x + 1));" "address"
check_prog "int x := 1; int* p := &x; *p := 7; print(x);" 7
check_prog "int x := 1; int* p := &x; *p := *p + 10; print(x);" 11
check_prog "int x := 1; int* p := &x; int** pp := &p; **pp := 9; print(x);" 9
check_raw "int g := 0; int main() { int* p := &g; *p := 5; print(g); }" 5
check_raw "int set(int* p, int v) { *p := v; return 0; } int main() { int x := 0; set(&x, 42); print(x); }" 42
check_raw "int swap(int* a, int* b) { int t := *a; *a := *b; *b := t; return 0; } int main() { int x := 1; int y := 2; swap(&x, &y); print(x); print(y); }" "2
1"
check_err_msg "int x := 1; *x := 2;" "dereference"

check_prog "i32 w := 0x04030201; u8* p := (u8*)&w; u8* q := p + 3; print(*(q - 1));" 3
check_prog "i32 w := 0x04030201; u8* p := (u8*)&w; print(*(p + 2));" 3
check_prog "i32 w := 0x04030201; u8* p := (u8*)&w; print(*(1 + p));" 2
check_prog "int a := 1; int b := 2; print(&a - &b);" 1
check_prog "int x := 0; int* p := &x; int* q := p + 2; print(q - p);" 2
check_prog "int* p := 0; print(p == 0);" 1
check_prog "i32 w := 0x04030201; u8* p := (u8*)&w; *(p + 1) := 9; print(w);" 67307777
check_prog "i32 w := 0; u8* p := (u8*)&w; u8* q := p + 3; print(q - p);" 3
check_err_msg "int x := 0; int* p := &x; print(p + p);" "two pointers"
check_err_msg "int x := 0; int* p := &x; print(1 - p);" "subtract a pointer"
check_err_msg "int* p := 5;" "type mismatch"
check_err_msg "int x := 0; int y := &x;" "type mismatch"
check_err_msg "int x := 0; int* p := &x; p := 3;" "type mismatch"

section "types"
check_prog "u8 a := 255; print(a);" 255
check_prog "i8 b := -128; print(b);" -128
check_prog "u8 c := 255; c := c + 1; print(c);" 0
check_prog "i8 d := 127; d := d + 1; print(d);" -128
check_prog "u16 e := 65535; e := e + 2; print(e);" 1
check_prog "i32 w := 258; u8* p := (u8*)&w; print(*p); print(*(p + 1));" "2
1"
check_prog "u8* p := 0; print((u64)(p + 1)); i32* q := 0; print((u64)(q + 1));" "1
4"
check_prog "u32 big := 4294967295; print(big);" 4294967295
check_prog "u32 big := 4294967295; print(big > 1);" 1
check_prog "u32 big := 4294967295; print(big / 2);" 2147483647
check_prog "u32 big := 4294967295; print(big % 10);" 5
check_prog "u32 big := 4294967295; print(big >> 28);" 15
check_prog "u32 big := 4294967295; print((big + 1) > 5);" 0
check_prog "i32 n := -8; print(n >> 1); print(n / 2);" "-4
-4"
check_prog "i32 x := 300; print((u8)x);" 44
check_prog "i32 x := 200; print((i8)x);" -56
check_prog "i32 x := 70000; print((u16)x);" 4464
check_prog "i32 x := -1; print((u32)x);" 4294967295
check_prog "i32 x := 5; print((bool)x);" 1
check_prog "u8 a := 200; i32 b := (i32)a + 100; print(b);" 300
check_prog "bool t := 3 > 2; print(t);" 1
check_prog "i32 v := 0; u32* fb := (u32*)&v; *fb := 7; print(v);" 7
check_prog "u32* z := (u32*)0; print(z == 0);" 1
check_raw "u8 f() { return 200; } int main() { print(f()); }" 200
check_raw "u8 g := 250; int main() { g := g + 10; print(g); }" 4
check_raw "i8 neg(i8 x) { return -x; } int main() { print(neg(-5)); }" 5
check_err_msg "u8 a := 300;" "does not fit"
check_err_msg "u8 a := -1;" "does not fit"
check_err_msg "bool b := 2;" "does not fit"
check_err_msg "i8 a := 1; i32 b := a;" "type mismatch"
check_err_msg "u8 a := 1; i32 b := 2; print(a + b);" "type mismatch"
check_err_msg "u32 a := 1; i32 b := 2; print(a < b);" "type mismatch"
check_err_msg "u8 a := 1; print(a + 300);" "does not fit"
check_err_msg "i32 w := 1; u8* p := &w;" "type mismatch"
check_err_raw "u8 f() { return 6767; } int main() { }" "does not fit"
check_err_raw "int f(int a) { return a; } int main() { print(f(1, 2)); }" "expects 1 argument"
check_err_raw "int f(u8 a) { return 1; } int main() { i32 x := 1; print(f(x)); }" "type mismatch"
check_err_raw "u8 g := 256; int main() { }" "does not fit"

section "compound assignment"
check_prog "i32 x := 10; x += 5; print(x); x -= 3; print(x); x *= 2; print(x); x /= 5; print(x); x %= 3; print(x);" "15
12
24
4
1"
check_prog "i32 x := 1; x |= 6; print(x); x &= 3; print(x); x ^= 1; print(x);" "7
3
2"
check_prog "i32 x := 2; x++; print(x); x--; x--; print(x);" "3
1"
check_prog "u8 c := 255; c++; print(c);" 0
check_prog "i32 x := 2; i32* p := &x; *p += 40; print(x); *p++; print(x);" "42
43"
check_prog "i32 w := 0x04030201; u8* p := (u8*)&w; p++; p++; p--; print(*p);" 2
check_raw "i32 g := 5; int main() { g += 2; g++; print(g); }" 8
check_err_msg "i32 x := 1; i32 y := x++;" "expected ';'"
check_err_msg "u8 c := 1; c += 300;" "does not fit"
check_err_msg "u8 c := 1; i32 d := 2; c += d;" "type mismatch"

section "arrays"
check_prog "i32 a[5]; a[0] := 7; a[4] := 9; print(a[0] + a[4]);" 16
check_prog "i32 a[3]; print(a[0] + a[1] + a[2]);" 0
check_prog "u8 b[4]; print(sizeof(b)); i64 c[3]; print(sizeof(c));" "4
24"
check_prog "i32 a[4]; i32* p := a; p[2] := 5; print(a[2]);" 5
check_prog "i32 a[4]; a[1] := 3; i32* p := &a; print(*(p + 1));" 3
check_prog "i32 g[3][4]; g[2][3] := 8; g[1][0] := 2; print(g[2][3] + g[1][0]); print(sizeof(g));" "10
48"
check_prog "u8 s[3]; s[0] := 'h'; s[1] := 'i'; s[2] := 0; print(s);" hi
check_raw "i32 tab[10]; int main() { tab[9] := 4; print(tab[9] + tab[0]); }" 4
check_err_msg "i32 a[3]; i32 b[3]; a := b;" "cannot assign to an array"
check_err_msg "i32 x := 1; print(x[0]);" "only arrays and pointers"
check_err_msg "i32 a[0];" "positive"

section "strings"
check_prog "print(\"hello\");" hello
check_prog "u8* s := \"abc\"; print(s[1]);" 98
check_prog "u8* s := \"tab\\there\"; print(s[3]);" 9
check_raw "u8* msg := \"global\"; int main() { print(msg); }" global
check_err_msg "i32* s := \"x\";" "type mismatch"

section "for / break / continue"
check_prog "i32 s := 0; for (i32 i := 1; i <= 10; i++) s += i; print(s);" 55
check_prog "i32 s := 0; for (i32 i := 0; i < 10; i++) { if (i == 5) break; s += i; } print(s);" 10
check_prog "i32 s := 0; for (i32 i := 0; i < 10; i++) { if (i % 2 == 0) continue; s += i; } print(s);" 25
check_prog "i32 i := 0; for (;;) { i++; if (i == 7) break; } print(i);" 7
check_prog "i32 i := 0; while (1) { i++; if (i < 3) continue; break; } print(i);" 3
check_prog "for (i32 i := 0; i < 2; i++) print(i); for (i32 i := 5; i < 7; i++) print(i);" "0
1
5
6"
check_prog "i32 c := 0; for (i32 i := 0; i < 3; i++) for (i32 j := 0; j < 3; j++) { if (j == 1) break; c++; } print(c);" 3
check_err_msg "break;" "outside of a loop"

section "scopes"
check_prog "i32 x := 1; { i32 x := 2; print(x); } print(x);" "2
1"
check_prog "{ i32 t := 1; print(t); } { i32 t := 2; print(t); }" "1
2"
check_err_msg "{ i32 t := 1; } print(t);" "undeclared variable"
check_err_msg "i32 x := 1; i32 x := 2;" "redeclared"

section "structs"
check_raw "struct P { i32 x; i32 y; } int main() { P p; p.x := 3; p.y := 4; print(p.x * p.y); }" 12
check_raw "struct P { u8 a; i32 b; u8 c; } int main() { print(sizeof(P)); }" 12
check_raw "struct P { i32 x; } void set(P* p) { p->x := 9; } int main() { P p; set(&p); print(p.x); }" 9
check_raw "struct P { i32 x; i32 y; } int main() { P a; a.x := 1; a.y := 2; P b := a; b.x := 5; print(a.x); print(b.x + b.y); }" "1
7"
check_raw "struct N { i32 v; N* next; } int main() { N a; N b; a.v := 1; b.v := 2; a.next := &b; b.next := 0; i32 s := 0; N* p := &a; while (p != 0) { s += p->v; p := p->next; } print(s); }" 3
check_raw "struct V { i32 xs[3]; } int main() { V v; v.xs[2] := 6; print(v.xs[2]); print(sizeof(v)); }" "6
12"
check_raw "struct P { i32 x; } P g; int main() { g.x := 4; print(g.x); }" 4
check_err_raw "struct P { i32 x; } int main() { P p; print(p.z); }" "no field 'z'"
check_err_raw "struct P { i32 x; } int main() { P p; print(p + 1); }" "cannot add"
check_err_raw "struct P { i32 x; } void f(P p) { }" "pass structs by pointer"

section "enums"
check_raw "enum C { RED, GREEN, BLUE } int main() { print(RED); print(BLUE); }" "0
2"
check_raw "enum T { A := 10, B, C := -1 } int main() { print(B); print(C); }" "11
-1"
check_raw "enum C { RED, GREEN } int main() { C c := GREEN; if (c == GREEN) print(1); }" 1
check_raw "enum C { RED, GREEN } int main() { u8 k := GREEN; print(k); }" 1

section "64-bit"
check_prog "i64 a := 5000000000; print(a + 1);" 5000000001
check_prog "u64 b := 9000000000000000000; print(b * 2);" 18000000000000000000
check_prog "i32 x := 7; i64 y := (i64)x * 1000000000; print(y);" 7000000000
check_prog "i64 m := -1; print((u64)m > 0);" 1
check_err_msg "i32 x := 5000000000;" "does not fit"

section "void, prototypes, extern"
check_raw "void hi() { print(1); } int main() { hi(); hi(); }" "1
1"
check_raw "void f(i32 x) { if (x > 0) return; print(0); } int main() { f(1); f(-1); }" 0
check_raw "i32 odd(i32 n); i32 even(i32 n) { if (n == 0) return 1; return odd(n - 1); } i32 odd(i32 n) { if (n == 0) return 0; return even(n - 1); } int main() { print(even(10)); }" 1
check_raw "extern i32 printf(u8* f, ...); int main() { printf(\"%d %s\n\", 5, \"x\"); }" "5 x"
check_raw "extern void* malloc(u64 n); extern void free(void* p); int main() { i32* p := malloc(8); p[1] := 3; print(p[1]); free(p); }" 3
check_err_raw "int main() { nope(); }" "undeclared function"
check_err_raw "void f() { } int main() { i32 x := f(); }" "no value"
check_err_raw "void f() { return 1; }" "cannot return a value"
check_err_raw "i32 f() { return; }" "must return a value"
check_err_raw "i32 f(i32 a); i32 f(u8 a) { return 1; }" "conflicting"

section "import"
check_raw "import \"$LIB\"; int main() { print(triple(4)); }" 12
check_raw "import \"$LIB\"; import \"$LIB\"; int main() { Pair p; p.b := 2; print(p.b); }" 2
check_raw "import \"$STD\"; int main() { print(strlen(\"four\")); print(str_eq(\"a\", \"a\")); }" "4
1"
check_raw "import \"$STD\"; int main() { u8* b := malloc(4); b[0] := 'o'; b[1] := 'k'; b[2] := 0; print_str(b); newline(); free(b); }" ok

section "error lines"
check_err_raw "int main() {
  i32 x := 1;
  y := 2;
}" ":3:"

section "vAlpha programs"
check_raw "int main() { bool comp[50]; i32 n := 0; for (i32 i := 2; i < 50; i++) { if (comp[i]) continue; n++; for (i32 j := i * i; j < 50; j += i) comp[j] := 1; } print(n); }" 15
check_raw "void sort(i32* a, i32 n) { for (i32 i := 0; i < n; i++) for (i32 j := 0; j + 1 < n - i; j++) if (a[j] > a[j + 1]) { i32 t := a[j]; a[j] := a[j + 1]; a[j + 1] := t; } } int main() { i32 a[6]; a[0] := 5; a[1] := 2; a[2] := 9; a[3] := 1; a[4] := 7; a[5] := 3; sort(a, 6); for (i32 i := 0; i < 6; i++) print(a[i]); }" "1
2
3
5
7
9"
check_raw "import \"$STD\"; void reverse(u8* s) { i64 n := (i64)strlen(s); for (i64 i := 0; i < n / 2; i++) { u8 t := s[i]; s[i] := s[n - 1 - i]; s[n - 1 - i] := t; } } int main() { u8 buf[16]; u8* src := \"nullC\"; for (i32 i := 0; i < 6; i++) buf[i] := src[i]; reverse(buf); print(buf); }" Cllun
check_raw "struct Stack { i32 data[8]; i32 top; } void push(Stack* s, i32 v) { s->data[s->top] := v; s->top++; } i32 pop(Stack* s) { s->top--; return s->data[s->top]; } int main() { Stack s; push(&s, 1); push(&s, 2); push(&s, 3); print(pop(&s) * 100 + pop(&s) * 10 + pop(&s)); }" 321

section "floats"
check_prog "f64 a := 1.5; f64 b := a * 2 + 0.25; print(b);" 3.25
check_prog "f32 h := 0.1; print(h);" 0.1
check_prog "f64 x := 2; print(x / 4);" 0.5
check_prog "print((i32)3.99); print((i32)-3.99);" "3
-3"
check_prog "i32 n := 7; print((f64)n / 2);" 3.5
check_prog "f64 a := 1.5; print(-a); print(a > 1.0); print(a == 1.5); print(a != 1.5);" "-1.5
1
1
0"
check_prog "f32 a := 2.5; f64 b := (f64)a; print(b * 2);" 5
check_prog "print(1e3); print(2.5e-1);" "1000
0.25"
check_prog "print(10.0 % 3.0);" 1
check_prog "print((u8)250.7); print((bool)0.0); print((bool)0.5);" "250
0
1"
check_prog "f32 xs[3]; xs[0] := 1; xs[1] := 2.5; xs[2] := 0.5; f32 s := 0; for (i32 i := 0; i < 3; i++) s += xs[i]; print(s);" 4
check_prog "f64 v := 0.0; if (v) print(1); else print(0);" 0
check_raw "struct B { f32 x; f64 y; } int main() { B b; b.x := 1.5; b.y := (f64)b.x * 2; print(b.y); print(sizeof(B)); }" "3
16"
check_raw "f64 g := 2.5; f64 half(f64 x) { return x / 2; } int main() { print(half(g)); }" 1.25
check_raw "extern f64 sqrt(f64 x); int main() { print(sqrt(16.0)); }" 4
check_raw "extern i32 printf(u8* f, ...); int main() { f32 a := 1.25; printf(\"%.2f\n\", a); }" 1.25
check_err_msg "i32 n := 2.5;" "type mismatch"
check_err_msg "f64 a := 1.0; i32 b := 2; print(a + b);" "cannot mix"
check_err_msg "f32 a := 1.0; f64 b := a;" "type mismatch"
check_err_msg "f64 a := 1.0; print(a & 1);" "need integers"
check_err_msg "f64 a := 1.0; i32* p := (i32*)a;" "floats and pointers"

section "error messages"
check_err_msg "i32 x := 5
print(x);" ":2:"
check_err_msg "i32 count := 0; print(cuont);" "did you mean 'count'"
check_err_raw "i32 square(i32 x) { return x * x; } int main() { print(sqaure(4)); }" "did you mean 'square'"
check_err_msg "i23 x := 5;" "did you mean 'i32'"
check_err_msg "u8 c := 300;" "holds 0 to 255"
check_err_msg "i8 c := 200;" "holds -128 to 127"
check_err_msg "i32 big := 1; u8 s := big;" "use a cast: (u8)"
check_err_msg "u8 a := 1; i32 b := 2; i32 c := a + b;" "e.g. (i32)"
check_err_msg "i32 x = 5;" "use ':=' to assign"
check_err_raw "struct P { i32 x; } void f(P* p) { p.x := 1; }" "use '->' instead"
check_err_raw "struct P { i32 xx; } int main() { P p; p.xy := 1; }" "did you mean 'xx'"
check_err_raw "i32 add(i32 a, i32 b) { return a + b; } int main() { print(add(1)); }" "declared as: i32 add(i32, i32)"
check_err_raw "print(1);" "go inside a function"
check_err_msg "print((1 + 2);" "found ';'"
check_err_raw "void hi() { } int main() { i32 x := hi(); }" "returns nothing"
check_err_raw "import \"/nonexistent/x.nc\"; int main() { }" "cannot find"

section "nullc command"
printf 'int main() { print(42); }\n' > /tmp/nullc_d.nc
if ./nullc /tmp/nullc_d.nc -o /tmp/nullc_d.bin 2>/dev/null && [ "$(/tmp/nullc_d.bin)" = "42" ]; then ok "-o builds a program"; else bad "-o builds a program"; fi
if [ "$(./nullc run /tmp/nullc_d.nc 2>/dev/null)" = "42" ]; then ok "run"; else bad "run"; fi
printf 'int main() { return 7; }\n' > /tmp/nullc_d.nc
./nullc run /tmp/nullc_d.nc >/dev/null 2>&1; if [ $? -eq 7 ]; then ok "run passes the exit code"; else bad "run passes the exit code"; fi
printf 'extern i32 printf(u8* f, ...);\nint main(i32 argc, u8** argv) { printf("%%d %%s\\n", argc, argv[1]); }\n' > /tmp/nullc_d.nc
if [ "$(./nullc run /tmp/nullc_d.nc hello 2>/dev/null)" = "2 hello" ]; then ok "run passes arguments"; else bad "run passes arguments"; fi
printf 'int main() { i32 x := 1 }\n' > /tmp/nullc_d.nc
if ./nullc /tmp/nullc_d.nc -o /tmp/nullc_d.bin 2>/dev/null; then bad "errors stop the build"; else ok "errors stop the build"; fi

section "regressions from harsh testing"
check_prog "u64 m := 18446744073709551615; print(m); print(m + 1);" "18446744073709551615
0"
check_prog "u64 m := 0xFFFFFFFFFFFFFFFF; print(m >> 60);" 15
check_err_msg "i64 m := 9223372036854775808;" "only 'u64'"
check_err_msg "u64 m := 18446744073709551616;" "more than 64 bits"
check_err_msg "i32 x := 5; print(x / 0);" "division by zero"
check_err_msg "print(1 / 0);" "division by zero"
check_err_msg "u8 x := 1; print(x << 9);" "out of range"
check_prog "u8 x := 1; i32 n := 3; print(x << n);" 8
check_err_raw "i32 f() { } int main() { }" "without returning"
check_err_raw "i32 f(i32 x) { if (x > 0) return 1; } int main() { }" "without returning"
check_err_raw "i32 f() { while (1) { break; } } int main() { }" "without returning"
check_raw "i32 f() { for (;;) { return 3; } } int main() { print(f()); }" 3
check_raw "i32 f(i32 x) { if (x > 0) return 1; else return 2; } int main() { print(f(0)); }" 2
check_err_raw "i32 f(i32 x); int main() { print(f(1)); }" "never defined"
check_raw "i32 f(i32 x); int main() { print(1); }" 1
check_err_raw "i32 f32(i32 x) { return x; } int main() { }" "reserved word"
check_err_raw "struct V { u8 t; } int main() { V v; i32 x := 1; print(x + v.t); }" ":1:56:"
check_raw "struct V { i32 x; i32 y; } struct R { V a; V b; u8 tag; } int main() { R r; r.b.y := 5; R q := r; q.b.y++; print(r.b.y + q.b.y); print(sizeof(R)); }" "11
20"

section "import search path"
mkdir -p /tmp/nullc_far
printf 'import "std.nc";\nint main() { print(strlen("abc")); }\n' > /tmp/nullc_far/x.nc
if [ "$(./nullc run /tmp/nullc_far/x.nc 2>/dev/null)" = "3" ]; then ok "std.nc found from another folder"; else bad "std.nc found from another folder"; fi
mkdir -p /tmp/nullc_libs
printf 'i32 seven() { return 7; }\n' > /tmp/nullc_libs/seven.nc
printf 'import "seven.nc";\nint main() { print(seven()); }\n' > /tmp/nullc_far/y.nc
if [ "$(NULLC_PATH=/tmp/nullc_libs ./nullc run /tmp/nullc_far/y.nc 2>/dev/null)" = "7" ]; then ok "NULLC_PATH"; else bad "NULLC_PATH"; fi
check_err_raw "import \"nope_nope.nc\"; int main() { }" "cannot find"
if ./nullc -check /tmp/nullc_far/x.nc; then ok "-check on a good file"; else bad "-check on a good file"; fi

section "C headers"
check_raw "import \"math.h\"; int main() { print(sqrt(16.0)); print(floor(2.7)); print(M_PI > 3.14 && M_PI < 3.15); }" "4
2
1"
check_raw "import \"stdio.h\"; int main() { printf(\"%d-%s\n\", 7, \"ok\"); fprintf(stdout, \"out\n\"); }" "7-ok
out"
check_raw "import \"stdio.h\"; int main() { FILE* f := fopen(\"/tmp/nullc_c.txt\", \"w\"); fputs(\"x\", f); fclose(f); print(f != 0); }" 1
check_raw "import \"string.h\"; import \"stdlib.h\"; int main() { u8* s := malloc(8); strcpy(s, \"abc\"); print(strlen(s)); print(abs(-3)); free(s); }" "3
3"
check_raw "import \"time.h\"; int main() { time_t now := time(0); tm* t := localtime(&now); print(t->tm_year + 1900 > 2000); print(sizeof(tm) >= 36); }" "1
1"
check_raw "import \"stdlib.h\"; int main() { print(EXIT_FAILURE); }" 1
check_raw "import \"stdio.h\"; import \"stdio.h\"; int main() { puts(\"once\"); }" once
check_raw "import \"stdint.h\"; int main() { uint8_t a := 255; int64_t b := -5; print(a); print(b); }" "255
-5"
check_err_raw "import \"no_such_header_x.h\"; int main() { }" "cannot read the C header"
check_err_raw "import \"math.h\"; int main() { f64 r := sqrtt(2.0); }" "did you mean 'sqrt'"
check_err_raw "import \"stdlib.h\"; int main() { i32 x := abs(1.5); }" "type mismatch"

section "assignment syntax"
check_err_prog "int x = 5;"
check_err_prog "int x := 5; x = 6;"
check_err_prog "int x := 1; if (x = 1) print(1);"

flush
echo
echo "passed: $pass  failed: $fail"
[ "$fail" -eq 0 ]
