#!/bin/sh
# nullC installer for macOS and Linux
#
#   curl -fsSL https://raw.githubusercontent.com/ahmadodeh9000/nullc/master/install.sh | sh
#
# or, inside a clone of the repo:   ./install.sh
# remove it again:                  ./install.sh uninstall
# install for every user:           curl -fsSL ... | sudo PREFIX=/usr/local sh
set -e

REPO="${NULLC_REPO:-https://raw.githubusercontent.com/ahmadodeh9000/nullc/master}"
PREFIX="${PREFIX:-$HOME/.local}"
BIN="$PREFIX/bin"
LIB="$PREFIX/lib/nullc"

say()  { printf '\033[1;32m==>\033[0m %s\n' "$1"; }
fail() { printf '\033[1;31merror:\033[0m %s\n' "$1" >&2; exit 1; }

if [ "${1:-}" = "uninstall" ]; then
  rm -f "$BIN/nullc"
  rm -rf "$LIB"
  say "nullc removed from $PREFIX"
  exit 0
fi

# 1. clang: nullC needs it to build programs
if ! command -v clang >/dev/null 2>&1; then
  case "$(uname)" in
    Darwin) fail "clang is missing. Run:  xcode-select --install   then run this installer again." ;;
    *)
      # how to run as admin: already root, sudo, doas, or su (not every system has sudo)
      if   [ "$(id -u)" = 0 ];              then AS_ROOT=""
      elif command -v sudo >/dev/null 2>&1; then AS_ROOT="sudo"
      elif command -v doas >/dev/null 2>&1; then AS_ROOT="doas"
      elif command -v su   >/dev/null 2>&1; then AS_ROOT="su"
      else fail "clang is missing and there is no sudo, doas or su to install it. Install clang yourself, then run this again."
      fi

      if   command -v apt-get >/dev/null 2>&1; then PKG="apt-get install -y clang"
      elif command -v dnf     >/dev/null 2>&1; then PKG="dnf install -y clang"
      elif command -v pacman  >/dev/null 2>&1; then PKG="pacman -S --noconfirm clang"
      elif command -v zypper  >/dev/null 2>&1; then PKG="zypper install -y clang"
      elif command -v apk     >/dev/null 2>&1; then PKG="apk add clang"
      else fail "clang is missing. Install it with your package manager, then run this again."
      fi

      say "clang is missing, installing it: ${AS_ROOT:+$AS_ROOT }$PKG"
      if [ "$AS_ROOT" = "su" ]; then
        su -c "$PKG"           # su takes the whole command as one string
      else
        $AS_ROOT $PKG
      fi
      ;;
  esac
fi

# 2. the source: use this folder if it has main.c, otherwise download it
if [ -f main.c ] && [ -f lib/std.nc ]; then
  SRC="$(pwd)"
else
  SRC="$(mktemp -d)"
  trap 'rm -rf "$SRC"' EXIT
  say "downloading nullC..."
  mkdir -p "$SRC/lib"
  if command -v curl >/dev/null 2>&1; then
    curl -fsSL "$REPO/main.c"     -o "$SRC/main.c"
    curl -fsSL "$REPO/lib/std.nc" -o "$SRC/lib/std.nc"
  elif command -v wget >/dev/null 2>&1; then
    wget -qO "$SRC/main.c"     "$REPO/main.c"
    wget -qO "$SRC/lib/std.nc" "$REPO/lib/std.nc"
  else
    fail "need curl or wget to download nullC"
  fi
fi

# 3. build and install
say "building nullc..."
clang -O2 -o "$SRC/nullc.bin" "$SRC/main.c"
mkdir -p "$BIN" "$LIB"
cp "$SRC/nullc.bin" "$BIN/nullc"
chmod 755 "$BIN/nullc"
cp "$SRC"/lib/*.nc "$LIB/"
rm -f "$SRC/nullc.bin"
say "installed $BIN/nullc"

# 4. editor support: install the nullC extension into every VS Code-style editor found
#    (skip with NULLC_NO_EDITOR=1)
if [ -z "${NULLC_NO_EDITOR:-}" ]; then
  EDITORS=""
  for ed in code codium cursor windsurf; do
    command -v "$ed" >/dev/null 2>&1 && EDITORS="$EDITORS $ed"
  done
  # macOS: VS Code is often installed without the 'code' command on PATH
  MACCODE="/Applications/Visual Studio Code.app/Contents/Resources/app/bin/code"
  if [ -x "$MACCODE" ] && ! command -v code >/dev/null 2>&1; then EDITORS="$EDITORS MACCODE"; fi

  if [ -n "$EDITORS" ]; then
    if [ -f "$SRC/editors/nullc.vsix" ]; then
      VSIX="$SRC/editors/nullc.vsix"
    else
      VSIX="$(mktemp -d)/nullc.vsix"
      if command -v curl >/dev/null 2>&1; then curl -fsSL "$REPO/editors/nullc.vsix" -o "$VSIX" || VSIX=""
      else wget -qO "$VSIX" "$REPO/editors/nullc.vsix" || VSIX=""
      fi
    fi
    if [ -n "$VSIX" ]; then
      for ed in $EDITORS; do
        if [ "$ed" = "MACCODE" ]; then cmd="$MACCODE"; name="VS Code"; else cmd="$ed"; name="$ed"; fi
        if "$cmd" --install-extension "$VSIX" --force >/dev/null 2>&1; then
          say "installed the nullC extension for $name"
        fi
      done
      [ "$VSIX" != "$SRC/editors/nullc.vsix" ] && rm -rf "$(dirname "$VSIX")"
    fi
  fi
fi

# 5. put it on PATH
case ":$PATH:" in
  *":$BIN:"*) say "done! try:  nullc run hello.nc" ;;
  *)
    case "$(basename "${SHELL:-sh}")" in
      zsh)  RC="$HOME/.zshrc" ;;
      bash) if [ "$(uname)" = "Darwin" ]; then RC="$HOME/.bash_profile"; else RC="$HOME/.bashrc"; fi ;;
      fish) RC="" ;;
      *)    RC="$HOME/.profile" ;;
    esac
    if [ -z "$RC" ]; then
      fish -c "fish_add_path $BIN" 2>/dev/null || true
    else
      LINE="export PATH=\"$BIN:\$PATH\""
      grep -qsF "$LINE" "$RC" || printf '\n# nullC\n%s\n' "$LINE" >> "$RC"
    fi
    say "done! open a new terminal, then try:  nullc run hello.nc"
    ;;
esac