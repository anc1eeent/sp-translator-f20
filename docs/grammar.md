# F20 grammar (EBNF)

Notation (Wirth's EBNF, as in the lab 5 guide):
terminals are in quotes, `|` separates alternatives, `( )` groups,
`[ ]` means "optional", `{ }` means "repeated zero or more times".

Terminals are token classes produced by the lexical analyzer (see `language.md`).
`identifier` and `number` are single tokens; their inner structure is checked by the lexer.

```
program               = 'STARTPROGRAM' declaration block ;
declaration           = 'VARIABLE' [ 'INT_4' variable-list ] ';' ;
variable-list         = identifier { ',' identifier } ;
block                 = 'STARTBLOK' statement ';' { statement ';' } 'ENDBLOK' ;
statement             = assignment | input | output | conditional | loop | block ;
assignment            = identifier '->' arithmetic-expression ;
input                 = 'READ' identifier ;
output                = 'WRITE' arithmetic-expression ;
conditional           = 'IF' '(' logical-expression ')' 'THEN' statement
                        [ 'ELSE' statement ] ;
loop                  = 'WHILE' '(' logical-expression ')' 'DO' statement ;

arithmetic-expression = term { ( 'ADD' | 'SUB' ) term } ;
term                  = factor { ( 'MUL' | 'DIV' | 'MOD' ) factor } ;
factor                = identifier | number | '(' arithmetic-expression ')' ;

logical-expression    = and-expression { '|' and-expression } ;
and-expression        = comparison { '&' comparison } ;
comparison            = '!' '(' logical-expression ')'
                      | '(' logical-expression ')'
                      | relation ;
relation              = arithmetic-expression comparison-operator arithmetic-expression ;
comparison-operator   = 'EQ' | 'NE' | 'LT' | 'GT' ;
```

## Operator precedence (highest first)

| Level | Operators | Rule |
|---|---|---|
| 1 | `( )` | factor, comparison |
| 2 | `MUL`, `DIV`, `MOD` | term |
| 3 | `ADD`, `SUB` | arithmetic-expression |
| 4 | `EQ`, `NE`, `LT`, `GT` | relation |
| 5 | `!` | comparison |
| 6 | `&` | and-expression |
| 7 | `\|` | logical-expression |

Binary operators of one level are left-associative: `_a SUB _b SUB _c` is `(_a SUB _b) SUB _c`.

## Decisions

- Assignment writes the variable on the left: `_x -> _a ADD 1`.
- The condition of `IF` and `WHILE` is always in parentheses (Pascal-style syntax from the variant table).
- `WRITE` prints any arithmetic expression (required by the course test programs).
- Every statement in a block ends with `;`, including nested blocks, `IF` and `WHILE`.
- A nested `ELSE` belongs to the nearest `IF` without `ELSE`.
- There is no unary minus: `-1` is written as `0 SUB 1`.

## Parenthesis in conditions

When a comparison starts with `(`, one token is not enough to tell what the parenthesis contains:

- `(_a EQ _b) & (_a EQ _c)` - a parenthesized logical expression;
- `(_a ADD _b) GT 1` - a parenthesized arithmetic expression inside a relation.

The parser first tries `'(' logical-expression ')'`. If that fails, or the closing parenthesis is
followed by an arithmetic or comparison operator, it goes back to the saved position and parses a
`relation` instead (recursive descent with backtracking). If both attempts fail, the error that got
further into the program is reported.

## Grammar rules and parser functions

| Rule | Function in `parser.cpp` |
|---|---|
| program | `program()` |
| declaration | `declaration()` |
| variable-list | `variableList()` |
| block | `block()` |
| statement | `statement()` |
| assignment | `assignment()` |
| input | `input()` |
| output | `output()` |
| conditional | `conditional()` |
| loop | `loop()` |
| arithmetic-expression | `arithmeticExpression()` |
| term | `term()` |
| factor | `factor()` |
| logical-expression | `logicalExpression()` |
| and-expression | `andExpression()` |
| comparison | `comparison()` |
| relation, comparison-operator | `relation()` |
