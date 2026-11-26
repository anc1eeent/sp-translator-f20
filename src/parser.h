/*
 * Course project: System Programming
 * Topic:   Development of a translator for the F20 programming language
 * Module:  parser.h - syntax analyzer (recursive descent)
 * Author:  Ivan Fedorchuk, group KI-301
 * Created: 2026-11-26
 */
#pragma once
#include <string>
#include <vector>
#include "token.h"

// A node of the parse tree.
// A nonterminal has a label like "<assignment>" and children;
// a terminal (token) has the token text as its label and no children.
struct ParseNode
{
    std::string            label;
    std::vector<ParseNode> children;
};

// The first syntax error found in the program
struct SyntaxError
{
    int         line = 0;     // line of the token where the error was found
    int         column = 0;   // column of that token
    std::string message;      // e.g. "expected 'THEN', found 'WRITE'"
};

// Everything the syntax analyzer produces
struct ParseResult
{
    bool        success = false;  // true if the program matches the grammar
    ParseNode   tree;             // parse tree (valid when success is true)
    SyntaxError error;            // the error (valid when success is false)
};

// Checks the token table against the F20 grammar and builds the parse tree.
// `tokens` must be the output of tokenize() without lexical errors
// (the last token is always EndOfFile).
ParseResult parse(const std::vector<Token>& tokens);

// Formats the parse tree as indented text:
//   <program>
//   |-- STARTPROGRAM
//   `-- <block>
std::string formatParseTree(const ParseNode& root);
