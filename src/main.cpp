/*
 * Course project: System Programming
 * Topic:   Development of a translator for the F20 programming language
 * Module:  main.cpp - entry point, command-line handling, output files
 * Author:  Ivan Fedorchuk, group KI-301
 * Created: 2026-11-12
 */
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "lexer.h"
#include "tables.h"
#include "token.h"

namespace fs = std::filesystem;

// Prints the keyword table with token codes (used for the lab report)
static void printKeywordTable()
{
    std::printf("%-14s | %4s | %s\n", "Keyword", "Code", "Class");
    std::printf("---------------+------+-------------\n");
    for (int i = 0; i < keywordCount(); i++)
    {
        const KeywordEntry& entry = keywordAt(i);
        std::printf("%-14s | %4d | %s\n",
                    entry.text,
                    static_cast<int>(entry.type),
                    tokenTypeName(entry.type));
    }
}

// Reads the whole file into `text`; returns false if the file cannot be opened
static bool readFile(const fs::path& path, std::string& text)
{
    std::ifstream in(path, std::ios::binary);
    if (!in)
        return false;
    std::ostringstream buffer;
    buffer << in.rdbuf();
    text = buffer.str();
    return true;
}

// Formats the token table and the identifier/constant tables
static std::string formatTokenTable(const LexResult& result)
{
    const char* rule =
        "+------+------+------------------+------+--------------+------------+\n";

    std::ostringstream out;
    char row[256];

    out << rule;
    out << "| Line | Col  | Lexeme           | Code | Class        | Value      |\n";
    out << rule;
    for (const Token& t : result.tokens)
    {
        if (t.type == TokenType::EndOfFile)
            continue;
        std::snprintf(row, sizeof(row), "| %4d | %4d | %-16s | %4d | %-12s | %10d |\n",
                      t.line, t.column, t.lexeme.c_str(),
                      static_cast<int>(t.type), tokenTypeName(t.type), t.value);
        out << row;
    }
    out << rule;

    out << "\nIdentifier table:\n";
    const auto& ids = result.identifiers.items();
    for (size_t i = 0; i < ids.size(); i++)
        out << "  " << i << "  " << ids[i] << "\n";
    if (ids.empty())
        out << "  (empty)\n";

    out << "\nConstant table:\n";
    const auto& consts = result.constants.items();
    for (size_t i = 0; i < consts.size(); i++)
        out << "  " << i << "  " << consts[i] << "\n";
    if (consts.empty())
        out << "  (empty)\n";

    return out.str();
}

// Formats the list of lexical errors
static std::string formatErrors(const LexResult& result)
{
    std::ostringstream out;
    if (result.errors.empty())
    {
        out << "No lexical errors found.\n";
        return out.str();
    }
    for (const LexError& e : result.errors)
    {
        out << "Lexical error (line " << e.line << ", col " << e.column << "): "
            << e.message;
        if (!e.lexeme.empty())
            out << ": '" << e.lexeme << "'";
        out << "\n";
    }
    out << "Total lexical errors: " << result.errors.size() << "\n";
    return out.str();
}

// Writes `text` to a file; returns false on failure
static bool writeFile(const fs::path& path, const std::string& text)
{
    std::ofstream out(path, std::ios::binary);
    if (!out)
        return false;
    out << text;
    return static_cast<bool>(out);
}

int main(int argc, char* argv[])
{
    if (!keywordTableIsSorted())
    {
        std::cout << "Internal error: keyword table is not sorted\n";
        return 2;
    }

    if (argc < 2)
    {
        std::cout << "Usage: f20 <file.f20> [--lex-only]\n"
                  << "       f20 --keywords\n";
        return 1;
    }

    std::string arg = argv[1];
    if (arg == "--keywords")
    {
        printKeywordTable();
        return 0;
    }

    fs::path inputPath = arg;
    std::string source;
    if (!readFile(inputPath, source))
    {
        std::cout << "Error: cannot open file " << inputPath.string() << "\n";
        return 1;
    }

    // Lexical analysis
    LexResult result = tokenize(source);

    std::string tokenText = formatTokenTable(result);
    std::string errorText = formatErrors(result);

    fs::path tokenPath = inputPath;
    tokenPath.replace_extension(".token");
    fs::path errorPath = inputPath;
    errorPath.replace_extension(".err");

    if (!writeFile(tokenPath, tokenText) || !writeFile(errorPath, errorText))
    {
        std::cout << "Error: cannot write output files\n";
        return 1;
    }

    std::cout << tokenText << "\n" << errorText << "\n";
    std::cout << "Lexical analysis completed: " << (result.tokens.size() - 1)
              << " tokens, " << result.errors.size() << " errors.\n"
              << "Token table: " << tokenPath.string() << "\n"
              << "Errors:      " << errorPath.string() << "\n";

    return result.errors.empty() ? 0 : 1;
}
