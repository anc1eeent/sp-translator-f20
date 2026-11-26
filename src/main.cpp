/*
 * Course project: System Programming
 * Topic:   Development of a translator for the F20 programming language
 * Module:  main.cpp - entry point, command-line handling, output files
 * Author:  Ivan Fedorchuk, group KI-301
 * Created: 2026-11-12
 * Updated: 2026-11-26 - syntax analysis (lab 5)
 */
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "lexer.h"
#include "parser.h"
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
static std::string formatLexErrors(const LexResult& result)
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

// Formats the result of the syntax analysis
static std::string formatSyntaxResult(const ParseResult& result)
{
    std::ostringstream out;
    if (result.success)
        out << "No syntax errors found. The program is syntax correct.\n";
    else
        out << "Syntax error (line " << result.error.line << ", col " << result.error.column
            << "): " << result.error.message << "\n";
    return out.str();
}

static void printUsage()
{
    std::cout << "Usage: f20 <file.f20> [--lex-only] [--tree]\n"
              << "       f20 --keywords\n"
              << "  --lex-only  lexical analysis only: print the token table\n"
              << "  --tree      print the parse tree on the screen\n";
}

int main(int argc, char* argv[])
{
    if (!keywordTableIsSorted())
    {
        std::cout << "Internal error: keyword table is not sorted\n";
        return 2;
    }

    // ---- command line ----
    std::string inputName;
    bool lexOnly = false;
    bool printTree = false;
    for (int i = 1; i < argc; i++)
    {
        std::string arg = argv[i];
        if (arg == "--keywords")
        {
            printKeywordTable();
            return 0;
        }
        else if (arg == "--lex-only")
            lexOnly = true;
        else if (arg == "--tree")
            printTree = true;
        else if (!arg.empty() && arg[0] == '-')
        {
            std::cout << "Unknown option: " << arg << "\n";
            printUsage();
            return 1;
        }
        else
            inputName = arg;
    }
    if (inputName.empty())
    {
        printUsage();
        return 1;
    }

    fs::path inputPath = inputName;
    std::string source;
    if (!readFile(inputPath, source))
    {
        std::cout << "Error: cannot open file " << inputPath.string() << "\n";
        return 1;
    }

    fs::path tokenPath = inputPath;
    tokenPath.replace_extension(".token");
    fs::path errorPath = inputPath;
    errorPath.replace_extension(".err");
    fs::path treePath = inputPath;
    treePath.replace_extension(".tree");

    // ---- lexical analysis (lab 4) ----
    LexResult lex = tokenize(source);
    std::string tokenText = formatTokenTable(lex);
    std::string errorText = formatLexErrors(lex);

    if (!writeFile(tokenPath, tokenText))
    {
        std::cout << "Error: cannot write " << tokenPath.string() << "\n";
        return 1;
    }

    if (lexOnly)
    {
        if (!writeFile(errorPath, errorText))
        {
            std::cout << "Error: cannot write " << errorPath.string() << "\n";
            return 1;
        }
        std::cout << tokenText << "\n" << errorText << "\n";
        std::cout << "Lexical analysis completed: " << (lex.tokens.size() - 1)
                  << " tokens, " << lex.errors.size() << " errors.\n"
                  << "Token table: " << tokenPath.string() << "\n"
                  << "Errors:      " << errorPath.string() << "\n";
        return lex.errors.empty() ? 0 : 1;
    }

    std::cout << "Lexical analysis: " << (lex.tokens.size() - 1) << " tokens, "
              << lex.errors.size() << " errors.\n";

    // ---- syntax analysis (lab 5) ----
    std::error_code ignored;
    fs::remove(treePath, ignored);           // do not leave a tree from an older run

    bool success = false;
    if (!lex.errors.empty())
    {
        errorText += "Syntax analysis was not performed because of lexical errors.\n";
    }
    else
    {
        ParseResult syntax = parse(lex.tokens);
        errorText += formatSyntaxResult(syntax);
        success = syntax.success;

        if (syntax.success)
        {
            std::string treeText = formatParseTree(syntax.tree);
            if (!writeFile(treePath, treeText))
            {
                std::cout << "Error: cannot write " << treePath.string() << "\n";
                return 1;
            }
            if (printTree)
                std::cout << "\n" << treeText << "\n";
        }
    }

    if (!writeFile(errorPath, errorText))
    {
        std::cout << "Error: cannot write " << errorPath.string() << "\n";
        return 1;
    }

    std::cout << errorText
              << "Token table: " << tokenPath.string() << "\n"
              << "Errors:      " << errorPath.string() << "\n";
    if (success)
        std::cout << "Parse tree:  " << treePath.string() << "\n";

    return success ? 0 : 1;
}
