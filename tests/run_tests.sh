#!/usr/bin/env bash
set -e

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
ROOT_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"

trap 'rm -f "$ROOT_DIR/test_arrays" "$ROOT_DIR/test_arrays.exe"' EXIT

gcc -std=c99 -Wall -Wextra -Wpedantic -I"$ROOT_DIR/dzlaba17/src" \
    "$ROOT_DIR/tests/test_arrays.c" "$ROOT_DIR/dzlaba17/src/arrays.c" \
    -o "$ROOT_DIR/test_arrays" -lm

"$ROOT_DIR/test_arrays"
