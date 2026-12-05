#!/bin/sh
# nullc test suite
# usage: ./test.sh

RARS="java -jar $HOME/Coding/rars/rars.jar"
MAXSTEPS=1000000      # stops runaway loops; delete "$MAXSTEPS" in run() if your RARS rejects it
SRC=/tmp/nullc_t.nc
ASM=/tmp/nullc_t.s

cc -Wall -Wextra -o nullc main.c || exit 1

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

# compile $SRC with nullc and run it in RARS; output goes to stdout.
# sed drops the "Program terminated by calling exit" line RARS prints
# when a program produces no output.
run() {
  ./nullc "$SRC" > "$ASM" 2>/dev/null || return 1
  $RARS nc $MAXSTEPS "$ASM" | sed '/^Program terminated by calling exit$/d'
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
check_err_prog "print(1);;"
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
check_err_msg "int := 5;" "expected variable name"
check_err_msg "int x 5;" "expected ':='"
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
check_raw "int helper() { print(1); } int main() { print(2); }" 2
check_raw "int main() { print(2); } int helper() { print(1); }" 2
check_raw "int f() { int a := 9; } int main() { int a := 5; print(a); }" 5
check_err_raw "print(1);" "expected a type"
check_err_raw "int main() print(1);" "expected '{'"
check_err_raw "int () { }" "expected function name"
check_err_raw "int main { }" "expected '('"

section "calls and return"
check_raw "int five() { return 5; } int main() { print(five()); }" 5
check_raw "int two() { return 2; } int main() { print(two() + two() * 3); }" 8
check_raw "int f() { print(7); } int main() { f(); f(); }" "7
7"
check_raw "int main() { return 1; print(2); }" ""
check_raw "int f() { if (1) return 1; return 2; } int main() { print(f()); }" 1
check_raw "int g() { int x := 10; return x * 2; } int main() { int x := 1; print(g() + x); }" 21
check_raw "int a() { return 3; } int b() { return a() + 1; } int main() { print(b()); }" 4
check_raw "int main() { print(1 + five()); } int five() { return 5; }" 6

section "parameters"
check_raw "int add(int a, int b) { return a + b; } int main() { print(add(2, 3)); }" 5
check_raw "int sub(int a, int b) { return a - b; } int main() { print(sub(10, 3)); }" 7
check_raw "int f(int a, int b, int c) { return a * 100 + b * 10 + c; } int main() { print(f(1, 2, 3)); }" 123
check_raw "int add(int a, int b) { return a + b; } int main() { print(add(add(1, 2), add(3, 4))); }" 10
check_raw "int inc(int x) { x := x + 1; return x; } int main() { int y := 5; print(inc(y)); print(y); }" "6
5"
check_raw "int sq(int x) { int r := x * x; return r; } int main() { print(sq(7)); }" 49
check_raw "int p(int a) { print(a); } int main() { p(4); p(9); }" "4
9"
check_err_raw "int f(int a, int a) { } int main() { }" "redeclared"
check_err_raw "int f(int a b) { } int main() { }" "expected ')'"
check_err_raw "int f(a) { } int main() { }" "expected a type"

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

check_prog "int a := 1; int b := 2; int* p := &a; print(*(p - 1));" 2
check_prog "int a := 1; int b := 2; int* p := &b; print(*(p + 1));" 1
check_prog "int a := 1; int b := 2; int* p := &b; print(*(1 + p));" 1
check_prog "int a := 1; int b := 2; print(&a - &b);" 1
check_prog "int x := 0; int* p := &x; int* q := p + 2; print(q - p);" 2
check_prog "int* p := 0; print(p == 0);" 1
check_prog "int a := 1; int b := 2; int* p := &a; *(p - 1) := 7; print(b);" 7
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
check_prog "u8* p := 0; print(p + 1); i32* q := 0; print(q + 1);" "1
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
check_prog "u32* fb := (u32*)268500992; *fb := 7; print(*fb);" 7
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
check_err_raw "int f(int a) { return a; } int main() { print(f(1, 2)); }" "expects 1 arguments"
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
check_prog "i32 a := 1; i32 b := 2; i32* p := &a; p--; print(*p);" 2
check_raw "i32 g := 5; int main() { g += 2; g++; print(g); }" 8
check_err_msg "i32 x := 1; i32 y := x++;" "expected ';'"
check_err_msg "u8 c := 1; c += 300;" "does not fit"
check_err_msg "u8 c := 1; i32 d := 2; c += d;" "type mismatch"

section "assignment syntax"
check_err_prog "int x = 5;"
check_err_prog "int x := 5; x = 6;"
check_err_prog "int x := 1; if (x = 1) print(1);"

flush
echo
echo "passed: $pass  failed: $fail"
[ "$fail" -eq 0 ]