#!/usr/bin/env sh
set -eu

ROOT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT_DIR"

make clean >/dev/null
make >/dev/null
OUTPUT=$(./lexer tests/lexer_test_input.c)

printf '%s\n' "$OUTPUT" | grep -F 'int                  -> KEYWORD' >/dev/null
printf '%s\n' "$OUTPUT" | grep -F '12                   -> CONSTANT' >/dev/null
printf '%s\n' "$OUTPUT" | grep -F '.5                   -> CONSTANT' >/dev/null
printf '%s\n' "$OUTPUT" | grep -F '+=                   -> OPERATOR' >/dev/null
printf '%s\n' "$OUTPUT" | grep -F '<<=                  -> OPERATOR' >/dev/null
printf '%s\n' "$OUTPUT" | grep -F 'CHARACTER LITERAL' >/dev/null
printf '%s\n' "$OUTPUT" | grep -F 'STRING LITERAL' >/dev/null
if printf '%s\n' "$OUTPUT" | grep -F 'fakeCommentToken' >/dev/null; then
    echo "Comment contents were incorrectly tokenized." >&2
    exit 1
fi

if ./lexer tests/does-not-exist.c >/dev/null 2>&1; then
    echo "Missing-file test unexpectedly succeeded." >&2
    exit 1
fi

echo "All lexer tests passed."
