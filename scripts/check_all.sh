#!/usr/bin/env bash
# check_all.sh — compile every complete program in the repository and
# build + test the multi-file projects (Chapters 16-18).
#
# Usage:  bash scripts/check_all.sh                 (Linux, macOS, WSL)
#         bash scripts/check_all.sh --no-sanitize   (Windows / MSYS2: skips make test)
#         CC=clang bash scripts/check_all.sh
set -u
CC="${CC:-gcc}"
SANITIZE=1
[ "${1:-}" = "--no-sanitize" ] && SANITIZE=0
FLAGS="-std=c17 -Wall -Wextra -pedantic -Werror"

root="$(cd "$(dirname "$0")/.." && pwd)"
tmp="$(mktemp -d)"
trap 'rm -rf "$tmp"' EXIT
failures=0
programs=0

echo "== Compiler: $($CC --version | head -n 1)"

# 1. Every canteen_io.h copy must be identical to the one in chapter-12
while IFS= read -r -d '' h; do
    if ! cmp -s "$h" "$root/chapter-12/canteen_io.h"; then
        echo "FAIL: ${h#$root/} differs from chapter-12/canteen_io.h"
        failures=$((failures + 1))
    fi
done < <(find "$root" -name canteen_io.h -print0)

# 2. Single-file programs (labs/ and snippets/ are deliberately skipped)
for src in "$root"/chapter-*/*.c; do
    programs=$((programs + 1))
    if ! "$CC" $FLAGS "$src" -o "$tmp/prog"; then
        echo "FAIL: ${src#$root/}"
        failures=$((failures + 1))
    fi
done
echo "== Compiled $programs single-file programs"

# 3. Multi-file projects
for proj in chapter-16/canteen_v16 chapter-17/canteen_v17 chapter-18/canteen_pro_v18; do
    dir="$root/$proj"
    echo "== $proj"
    ( cd "$dir" && make -s clean >/dev/null && make -s CC="$CC" ) || { echo "FAIL: make in $proj"; failures=$((failures + 1)); }
    if [ $SANITIZE = 1 ] && grep -q '^test:' "$dir/Makefile"; then
        ( cd "$dir" && make -s test CC="$CC" ) || { echo "FAIL: make test in $proj"; failures=$((failures + 1)); }
    fi
    if grep -q '^release:' "$dir/Makefile"; then
        ( cd "$dir" && make -s release CC="$CC" ) || { echo "FAIL: make release in $proj"; failures=$((failures + 1)); }
    fi
    ( cd "$dir" && make -s clean >/dev/null )
done

if [ $failures -eq 0 ]; then
    echo "== ALL CHECKS PASSED"
else
    echo "== $failures CHECK(S) FAILED"
    exit 1
fi
