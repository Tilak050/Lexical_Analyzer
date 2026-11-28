# C Lexical Analyzer

A small, modular lexical analyzer written in C. It reads a C source file and identifies common token categories, printing each token alongside its classification.

## Features

- Recognizes a useful subset of C keywords.
- Identifies identifiers and basic decimal integer/floating-point constants.
- Recognizes common single-, double-, and triple-character operators.
- Identifies punctuation and other common special symbols.
- Handles string and character literals, including escaped characters.
- Skips single-line (`//`) and block (`/* ... */`) comments.
- Accepts an input filename as a command-line argument.
- Uses bounded token storage and reports overlong literals/tokens as unknown rather than writing past the buffer.

## Project structure

```text
C-Lexical-Analyzer/
├── main.c
├── lexer.c
├── lexer.h
├── types.h
├── input.c
├── Makefile
├── LICENSE.txt
├── README.md
├── .gitignore
├── .editorconfig
└── tests/
    ├── lexer_test_input.c
    └── run_tests.sh
```

## Requirements

- GCC or another C11-compatible compiler
- GNU Make (optional, but recommended)

## Build

```bash
make
```

The build uses `-std=c11 -Wall -Wextra -Wpedantic -Werror -O2`.

You can also compile directly:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -O2 main.c lexer.c -o lexer
```

## Run

Use the included sample input:

```bash
./lexer input.c
```

If no filename is supplied, the program looks for `input.c` in the current working directory:

```bash
./lexer
```

## Clean build files

```bash
make clean
```

## Tests

Run the included regression checks with:

```bash
./tests/run_tests.sh
```

## Scope and limitations

This is an educational lexer for a subset of C, not a complete, standards-compliant C front end. It does not build a symbol table or parse C grammar. Preprocessor directives are tokenized as ordinary punctuation and identifiers rather than expanded. Numeric recognition currently focuses on decimal integer and floating-point forms; hexadecimal, octal, binary, and integer suffix forms are not fully implemented. Some advanced C lexical rules and universal character names are outside its scope.

## Copyright

Copyright (c) 2026 Tilak.

This project is published for portfolio and
educational demonstration purposes.

All rights reserved. No additional license
is granted for this software.
