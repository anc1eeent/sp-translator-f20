/*
 * Course project: System Programming
 * Topic:   Development of a translator for the F20 programming language
 * Module:  tables.cpp - translator tables: keywords, identifiers, constants
 * Author:  Ivan Fedorchuk, group KI-301
 * Created: 2026-11-12
 */
#include "tables.h"
#include <cstring>

 // Keyword table. MUST stay sorted by text (byte order, as strcmp compares).
static const KeywordEntry kKeywords[] =
{
    { "ADD",          TokenType::Add          },
    { "DIV",          TokenType::Div          },
    { "DO",           TokenType::Do           },
    { "ELSE",         TokenType::Else         },
    { "ENDBLOK",      TokenType::EndBlok      },
    { "EQ",           TokenType::Eq           },
    { "GT",           TokenType::Gt           },
    { "IF",           TokenType::If           },
    { "INT_4",        TokenType::Int4         },
    { "LT",           TokenType::Lt           },
    { "MOD",          TokenType::Mod          },
    { "MUL",          TokenType::Mul          },
    { "NE",           TokenType::Ne           },
    { "READ",         TokenType::Read         },
    { "STARTBLOK",    TokenType::StartBlok    },
    { "STARTPROGRAM", TokenType::StartProgram },
    { "SUB",          TokenType::Sub          },
    { "THEN",         TokenType::Then         },
    { "VARIABLE",     TokenType::Variable     },
    { "WHILE",        TokenType::While        },
    { "WRITE",        TokenType::Write        },
};

static const int kKeywordCount = sizeof(kKeywords) / sizeof(kKeywords[0]);

int keywordCount()
{
    return kKeywordCount;
}

const KeywordEntry& keywordAt(int i)
{
    return kKeywords[i];
}

// Binary search in the sorted keyword table
bool findKeyword(const std::string& word, TokenType& type)
{
    int left = 0;
    int right = kKeywordCount - 1;

    while (left <= right)
    {
        int middle = (left + right) / 2;
        int cmp = std::strcmp(word.c_str(), kKeywords[middle].text);

        if (cmp == 0)           // found
        {
            type = kKeywords[middle].type;
            return true;
        }
        if (cmp < 0)            // the word is in the left half
            right = middle - 1;
        else                    // the word is in the right half
            left = middle + 1;
    }
    return false;               // not a keyword
}

bool keywordTableIsSorted()
{
    for (int i = 1; i < kKeywordCount; i++)
    {
        if (std::strcmp(kKeywords[i - 1].text, kKeywords[i].text) >= 0)
            return false;
    }
    return true;
}

int NameTable::insert(const std::string& name)
{
    auto it = index_.find(name);
    if (it != index_.end())
        return it->second;          // already in the table

    int position = static_cast<int>(names_.size());
    names_.push_back(name);
    index_[name] = position;
    return position;
}

int NameTable::find(const std::string& name) const
{
    auto it = index_.find(name);
    return it != index_.end() ? it->second : -1;
}