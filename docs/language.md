# The F20 programming language

Variant 20 (Fedorchuk I. V., group KI-301). Language name: first letter of the surname + last two digits
of the variant number → **F20**. Source files use the `.f20` extension.

## Program layout

```
#* Program name *#
STARTPROGRAM
VARIABLE INT_4 _a, _b, _x;
STARTBLOK
    READ _a;
    _x -> _a ADD 10;
    WRITE _x;
ENDBLOK
```

## Terminal symbols and keywords

| Lexeme | Meaning |
|---|---|
| `STARTPROGRAM` | start of the program |
| `VARIABLE` | variable declaration section |
| `INT_4` | data type: 32-bit signed integer |
| `STARTBLOK` | start of a block (program body or compound statement) |
| `ENDBLOK` | end of a block |
| `READ` | input statement |
| `WRITE` | output statement |
| `IF`, `THEN`, `ELSE` | conditional statement |
| `WHILE`, `DO` | loop statement |
| `->` | assignment |
| `ADD`, `SUB`, `MUL`, `DIV`, `MOD` | addition, subtraction, multiplication, division, remainder |
| `EQ`, `NE`, `LT`, `GT` | equal, not equal, less than, greater than |
| `!`, `&`, `\|` | logical NOT, AND, OR |
| `(`, `)` | parentheses |
| `;` | end of a statement / declaration |
| `,` | separator in the variable list |
| `#*` … `*#` | comment (may span several lines) |
| `A`…`Z` | uppercase Latin letters (keywords) |
| `a`…`z` | lowercase Latin letters (identifiers) |
| `_` | first character of an identifier |
| `0`…`9` | digits |
| space, tab, `\r`, `\n` | whitespace, ignored |

Keywords are uppercase only: `startprogram` or `Read` is an error.

## Lexeme rules

- **Identifier**: starts with `_`, followed only by lowercase Latin letters; total length 2 to 4 characters
  including `_` (`_a`, `_ab`, `_abc`). Errors: `_`, `_abcd`, `_aB`, `_a1`.
- **Number**: a sequence of digits without a sign, value not greater than 2 147 483 647 (INT_4 limit).
  Negative values are written as an expression, e.g. `0 SUB 1`.
- **Comment**: from `#*` to `*#`; may contain any characters, including non-Latin letters and line breaks.
  An unterminated comment is an error.
- `-` is valid only as part of `->`; `#` is valid only as part of `#*`.

## Token classes and codes

A token code is the ordinal of the `TokenType` enumerator (see `src/token.h`).

| Code | Class (TokenType) | Lexeme | Group |
|---:|---|---|---|
| 0 | StartProgram | `STARTPROGRAM` | keywords |
| 1 | Variable | `VARIABLE` | keywords |
| 2 | StartBlok | `STARTBLOK` | keywords |
| 3 | EndBlok | `ENDBLOK` | keywords |
| 4 | Int4 | `INT_4` | keywords |
| 5 | Read | `READ` | keywords |
| 6 | Write | `WRITE` | keywords |
| 7 | If | `IF` | keywords |
| 8 | Then | `THEN` | keywords |
| 9 | Else | `ELSE` | keywords |
| 10 | While | `WHILE` | keywords |
| 11 | Do | `DO` | keywords |
| 12 | Add | `ADD` | arithmetic operators |
| 13 | Sub | `SUB` | arithmetic operators |
| 14 | Mul | `MUL` | arithmetic operators |
| 15 | Div | `DIV` | arithmetic operators |
| 16 | Mod | `MOD` | arithmetic operators |
| 17 | Eq | `EQ` | comparison operators |
| 18 | Ne | `NE` | comparison operators |
| 19 | Lt | `LT` | comparison operators |
| 20 | Gt | `GT` | comparison operators |
| 21 | Not | `!` | logical operators |
| 22 | And | `&` | logical operators |
| 23 | Or | `\|` | logical operators |
| 24 | Assign | `->` | assignment |
| 25 | Identifier | `_abc` | identifiers |
| 26 | Number | `123` | numeric constants |
| 27 | LBracket | `(` | separators |
| 28 | RBracket | `)` | separators |
| 29 | Semicolon | `;` | separators |
| 30 | Comma | `,` | separators |
| 31 | Unknown | — | unknown lexeme (error) |
| 32 | EndOfFile | — | service token: end of file |

## Decisions to confirm with the instructor

1. Identifier length "Low4": taken as "up to 4 characters including `_`".
2. Negative numbers: taken as "unsigned only, write `0 SUB 1`".
3. Direction of `->`: taken as `_x -> expression` (the variable is on the left).
4. Declarations: `VARIABLE INT_4 _a, _b;` (the type follows `VARIABLE`).
5. The condition of `IF` and `WHILE` is always in parentheses; `WRITE` prints any arithmetic expression.

The full grammar is in `grammar.md`.
