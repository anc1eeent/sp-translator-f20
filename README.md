# sp-translator-f20

Translator for the F20 programming language (variant 20) — course project and labs
for "System Programming, part 2". C++17, CMake, Visual Studio.

| Stage | Lab | Files | Status |
|---|---|---|---|
| Lexical analyzer (finite-state machine) | Lab 4 | `src/lexer.*`, `src/tables.*`, `src/token.*` | done (tag `lab4`) |
| Syntax analyzer (recursive descent) | Lab 5 | `src/parser.*` | done (tag `lab5`) |
| Semantic analysis, C code generation | course project | — | planned |

Language description: `docs/language.md`, grammar: `docs/grammar.md`.

## Build

Open the folder in Visual Studio (File → Open → Folder) and build with Ctrl+Shift+B,
or from a terminal:

```
cmake -S . -B build
cmake --build build
```

## Run

```
f20 <file.f20>              lexical + syntax analysis
f20 <file.f20> --tree       ... and print the parse tree
f20 <file.f20> --lex-only   lexical analysis only, print the token table (lab 4)
f20 --keywords              print the keyword table
```

Output files are written next to the input file:
`.token` (token, identifier and constant tables), `.err` (errors or "no errors"),
`.tree` (parse tree, only for a syntactically correct program).

## Tests

- `tests/lexer` — lexical tests (run with `--lex-only`)
- `tests/programs` — the three course test programs: `linear`, `branch`, `loop`
- `tests/parser` — one syntax error per file
