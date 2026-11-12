/*
 * Course project: System Programming
 * Topic:   Development of a translator for the F20 programming language
 * Module:  lexer.h - lexical analyzer (finite-state machine)
 * Author:  Ivan Fedorchuk, group KI-301
 * Created: 2026-11-12
 */
#pragma once
#include <string>
#include <vector>
#include "tables.h"
#include "token.h"

// Maximum identifier length, including the leading '_' ("Low4" in the variant)
const int MAX_IDENTIFIER_LENGTH = 4;

// Largest value of the INT_4 type (32-bit signed integer)
const long long MAX_INT4_VALUE = 2147483647LL;

// A lexical error found in the source text
struct LexError
{
    int         line;     // line where the bad lexeme starts
    int         column;   // column where the bad lexeme starts
    std::string lexeme;   // text of the bad lexeme
    std::string message;  // description of the error
};

// Everything the lexical analyzer produces
struct LexResult
{
    std::vector<Token>    tokens;       // token table; always ends with EndOfFile
    std::vector<LexError> errors;       // lexical errors (empty if none)
    NameTable             identifiers;  // identifier table
    NameTable             constants;    // numeric constant table
};

// Splits the source text of an F20 program into tokens
LexResult tokenize(const std::string& source);
