#!/bin/sh
# nullc test suite
# usage: ./test.sh

RARS="java -jar $HOME/Coding/rars/rars.jar"
SRC=/tmp/nullc_t.nc
ASM=/tmp/nullc_t.s

cc -Wall -Wextra -o nullc main.c || exit 1

pass=0
fail=0

ok()  { echo "ok:   $1"; pass=$((pass + 1)); }
bad() { echo "FAIL: $1"; fail=$((fail + 1)); }

# compile $SRC with nullc and run it in RARS; output goes to stdout.
# sed drops the "Program terminated by calling exit" line RARS prints
# when a program produces no output.
run() {
  ./nullc "$SRC" > "$ASM" 2>/dev/null || return 1
  $RARS nc 1000000 "$ASM" | sed '/^Program terminated by calling exit$/d'
}

# check "expr" expected        -> wraps the expression in print(...);
check() {
  printf 'print(%s);\n' "$1" > "$SRC"
  got=$(run) || { bad "$1 (nullc rejected it)"; return; }
  if [ "$got" = "$2" ]; then ok "$1"; else bad "$1 (got '$got', want '$2')"; fi
}

# check_prog "program" expected  -> program is used as-is
check_prog() {
  printf '%s\n' "$1" > "$SRC"
  got=$(run) || { bad "prog: $1 (nullc rejected it)"; return; }
  if [ "$got" = "$2" ]; then ok "prog: $1"
  else bad "prog: $1 (got '$got', want '$2')"; fi
}

# check_err "expr"  -> nullc must reject print(expr);
check_err() {
  printf 'print(%s);\n' "$1" > "$SRC"
  if ./nullc "$SRC" > /dev/null 2>&1; then bad "$1 (should error)"
  else ok "$1 (error)"; fi
}

# check_err_prog "program"  -> nullc must reject the program
check_err_prog() {
  printf '%s\n' "$1" > "$SRC"
  if ./nullc "$SRC" > /dev/null 2>&1; then bad "prog: $1 (should error)"
  else ok "prog: $1 (error)"; fi
}

# check_err_msg "program" "text"  -> nullc must reject it AND stderr must contain text
check_err_msg() {
  printf '%s\n' "$1" > "$SRC"
  if err=$(./nullc "$SRC" 2>&1 > /dev/null); then
    bad "prog: $1 (should error)"
  else
    case "$err" in
      *"$2"*) ok "prog: $1 (error: $2)" ;;
      *)      bad "prog: $1 (got error '$err', want '$2')" ;;
    esac
  fi
}

echo "== add / sub =="
check "60 + 7" 67
check "2 + 3 + 1" 6
check "1 + 2 + 3 + 4" 10
check "10 - 3 - 2" 5
check "10 - 3 + 2" 9

echo "== mul / div / mod, precedence =="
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

echo "== parentheses =="
check "(1 + 4) * (12 / 4)" 15
check "(1 + 2) * 3" 9
check "2 * (3 + 4)" 14
check "((2))" 2
check "1 + (2 * (3 + 4))" 15
check "10 - (3 - 2)" 9

echo "== unary minus =="
check "-5" -5
check "3 * -2" -6
check "-(2 + 3)" -5
check "- - 4" 4
check "-2 + 3" 1
check "1 - -2" 3

echo "== expression errors =="
check_err "(1 + 2"
check_err "1 + 2)"
check_err "-"
check_err "()"
check_err "1 2"
check_err "1 + "
check_err "+ 1"

echo "== statements =="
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

echo "== declarations =="
check_prog "int x = 5; print(x);" 5
check_prog "int a = 6; int b = 7; print(a * b);" 42
check_prog "int my_var2 = 3; print(-my_var2 * 2);" -6
check_prog "int _t = 4; print(_t);" 4
check_prog "int a = 1; int b = 2; int c = 3; print(c); print(a);" "3
1"
check_prog "int a = 2; print(a + a * a);" 6
check_prog "int a = 5; int b = a * 2; print(b);" 10
check_prog "int ab = 1; int a = 2; print(ab);" 1
check_err_msg "print(y);" "undeclared variable 'y'"
check_err_msg "int x = 1; int x = 2;" "redeclared"
check_err_msg "int x = x + 1;" "undeclared variable 'x'"
check_err_msg "int = 5;" "expected variable name"
check_err_msg "int x 5;" "expected '='"
check_err_prog "int x = 5"

echo "== assignment =="
check_prog "int x = 1; x = x + 1; print(x);" 2
check_prog "int a = 6;
int b = 7;
print(a * b);
a = a + 1;
print(a);" "42
7"
check_prog "int x = 5; x = -x; print(x);" -5
check_prog "int a = 10; int b = a; a = 1; print(b); print(a);" "10
1"
check_prog "int x = 1; x = 2; x = 3; print(x);" 3
check_err_msg "y = 3;" "undeclared variable 'y'"
check_err_msg "int x = 1; x 2;" "expected '='"
check_err_prog "int x = 1; x = 2"

echo "== comparisons =="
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
check "(1 < 2) + (3 < 4)" 2
check_prog "int x = 5; print(x >= 5); print(x != 5);" "1
0"
check_err "1 <"
check_err "< 1"
check_err "1 ! 2"

echo "== blocks =="
check_prog "{ print(1); print(2); }" "1
2"
check_prog "{ }" ""
check_prog "{ { print(3); } }" 3
check_prog "int x = 1; { x = x + 1; print(x); } print(x);" "2
2"
check_prog "{ int y = 5; print(y); }" 5
check_err_msg "{ print(1);" "expected '}'"
check_err_msg "print(1); }" "expected a statement"


echo "== if / else =="
check_prog "if (1) print(1);" 1
check_prog "if (0) print(1);" ""
check_prog "if (1) print(1); else print(2);" 1
check_prog "if (0) print(1); else print(2);" 2
check_prog "int x = 5; if (x > 3) { print(1); print(2); }" "1
2"
check_prog "int x = 5; if (x == 1) print(1); else if (x == 5) print(5); else print(0);" 5
check_prog "if (1) if (0) print(1); else print(2);" 2
check_prog "if (1) { if (1) print(1); } if (1) print(2);" "1
2"
check_prog "int x = 0; if (1) x = 7; print(x);" 7
check_err_msg "if 1 print(1);" "expected '('"
check_err_msg "if (1 print(1);" "expected ')'"
check_err_prog "else print(1);"

echo "== while =="
check_prog "int i = 1; int sum = 0; while (i <= 10) { sum = sum + i; i = i + 1; } print(sum);" 55
check_prog "while (0) print(1);" ""
check_prog "int i = 3; while (i > 0) { print(i); i = i - 1; }" "3
2
1"
check_prog "int n = 5; int f = 1; while (n > 1) { f = f * n; n = n - 1; } print(f);" 120
check_prog "int i = 0; int c = 0; while (i < 3) { int j = 0; while (j < 3) { c = c + 1; j = j + 1; } i = i + 1; } print(c);" 9
check_prog "int i = 0; int s = 0; while (i < 10) { if (i % 2 == 0) s = s + i; i = i + 1; } print(s);" 20
check_err_msg "while 1 print(1);" "expected '('"


echo "== logical =="
check "!0" 1
check "!5" 0
check "!!7" 1
check "!1 + 1" 1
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
check_prog "int i = 0; while (i < 10 && i != 5) i = i + 1; print(i);" 5
check_prog "int x = 3; if (!(x == 3)) print(1); else print(2);" 2
check_err "1 & 2"
check_err "1 | 2"
check_err "1 &&"



echo
echo "passed: $pass  failed: $fail"
[ "$fail" -eq 0 ]
