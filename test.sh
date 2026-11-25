#!/bin/sh
RARS="java -jar $HOME/Coding/rars/rars.jar"
cc -Wall -Wextra -o nullc main.c || exit 1

check() {   # check "source" expected-output
  ./nullc "$1" > /tmp/t.s 2>/dev/null || { echo "FAIL (compile): $1"; return; }
  got=$($RARS nc /tmp/t.s)
  if [ "$got" = "$2" ]; then echo "ok:   $1"
  else echo "FAIL: $1 (got '$got', want '$2')"; fi
}

check_err() {   # check_err "source": nullc must reject it
  if ./nullc "$1" > /dev/null 2>&1; then echo "FAIL (should error): $1"
  else echo "ok:   $1 (error)"; fi
}

check "60 + 7" 67
check "2 + 3 + 1" 6
check "1 + 2 + 3 + 4" 10
check "10 - 3 - 2" 5
check "10 - 3 + 2" 9
check "5 + 10 * 4" 45
check "1 + 2 * 3" 7
check "2 * 3 + 4 * 5" 26
check "10 - 2 * 3" 4
check "2 * 3 * 4" 24
check "7 / 2" 3
check "8 / 2 / 2" 2
check "8 / 2 * 4" 16
check "10 - 6 / 2" 7
check "(1 + 4) * (12 / 4)" 15
check "7 % 3" 1
check "10 - 7 % 4" 7
check "-7 % 3" -1
check "2 * 7 % 4" 2
check "7 % 4 * 3" 9
check "(1 + 2) * 3" 9
check "2 * (3 + 4)" 14
check "((2))" 2
check "1 + (2 * (3 + 4))" 15
check "10 - (3 - 2)" 9
check "-5" -5
check "3 * -2" -6
check "-(2 + 3)" -5
check "- - 4" 4
check "-2 + 3" 1
check "1 - -2" 3

check_err "(1 + 2"
check_err "1 + 2)"
check_err "-"

check_err "()"
check_err "1 2"
check_err "1 +"
check_err "+ 1"
