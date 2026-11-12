/*
 * Course project: System Programming
 * Topic:   Development of a translator for the F20 programming language
 * Module:  token.h - token classes and the token structure
 * Author:  Ivan Fedorchuk, group KI-301
 * Created: 2026-11-12
 */
#pragma once
#include <string>

 // Token classes of the F20 language.
 // The numeric value of each enumerator is the token code in the token table.
enum class TokenType
{
    // keywords
    StartProgram,   // STARTPROGRAM
    Variable,       // VARIABLE
    StartBlok,      // STARTBLOK
    EndBlok,        // ENDBLOK
    Int4,           // INT_4
    Read,           // READ
    Write,          // WRITE
    If,             // IF
    Then,           // THEN
    Else,           // ELSE
    While,          // WHILE
    Do,             // DO

    // arithmetic operators
    Add,            // ADD
    Sub,            // SUB
    Mul,            // MUL
    Div,            // DIV
    Mod,            // MOD

    // comparison operators
    Eq,             // EQ
    Ne,             // NE
    Lt,             // LT
    Gt,             // GT

    // logical operators
    Not,            // !
    And,            // &
    Or,             // |

    Assign,         // ->

    Identifier,     // _abc
    Number,         // 123

    // separators
    LBracket,       // (
    RBracket,       // )
    Semicolon,      // ;
    Comma,          // ,

    Unknown,        // unrecognized lexeme (error)
    EndOfFile       // end of input (sentinel token for the parser)
};

// Information about a single token
struct Token
{
    TokenType   type = TokenType::Unknown; // token class
    std::string lexeme;                      // token text as it appears in the source
    int         value = 0;                  // numeric value (Number tokens only)
    int         line = 0;                  // line number
    int         column = 0;                  // column number
};

// Returns the printable name of a token class
const char* tokenTypeName(TokenType type);