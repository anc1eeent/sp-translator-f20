/*
 * Course project: System Programming
 * Topic:   Development of a translator for the F20 programming language
 * Module:  tables.h - translator tables: keywords, identifiers, constants
 * Author:  Ivan Fedorchuk, group KI-301
 * Created: 2026-11-12
 */
#pragma once
#include <string>
#include <unordered_map>
#include <vector>
#include "token.h"

 // ---------------------------------------------------------------------------
 // Keyword table (constant table).
 // Holds every word lexeme of F20: keywords and word operators (ADD, EQ, ...).
 // The table is sorted by text, so a lookup uses binary search: O(log n).
 // ---------------------------------------------------------------------------

struct KeywordEntry
{
    const char* text;   // lexeme text, e.g. "WHILE"
    TokenType   type;   // token class assigned to it
};

// Number of entries in the keyword table
int keywordCount();

// Returns the i-th entry of the keyword table (0 <= i < keywordCount())
const KeywordEntry& keywordAt(int i);

// Searches the keyword table for `word`.
// On success stores the token class in `type` and returns true.
bool findKeyword(const std::string& word, TokenType& type);

// Checks that the keyword table is sorted (binary search requires it)
bool keywordTableIsSorted();

// ---------------------------------------------------------------------------
// Variable tables: identifiers and numeric constants found in the program.
// Each distinct value is stored once; its index is its number in the table.
// Lookup and insertion use a hash map: O(1) on average.
// ---------------------------------------------------------------------------

class NameTable
{
public:
    // Returns the index of `name`, adding it to the table if it is new
    int insert(const std::string& name);

    // Returns the index of `name`, or -1 if it is not in the table
    int find(const std::string& name) const;

    // All names in order of first appearance
    const std::vector<std::string>& items() const { return names_; }

private:
    std::vector<std::string>             names_;  // names in order of appearance
    std::unordered_map<std::string, int> index_;  // name -> position in names_
};