/*
 * Course project: System Programming
 * Topic:   Development of a translator for the F20 programming language
 * Module:  parser.cpp - syntax analyzer (recursive descent)
 * Author:  Ivan Fedorchuk, group KI-301
 * Created: 2026-11-26
 *
 * Each grammar rule (see docs/grammar.md) is implemented by one function.
 * A function reads the tokens of its construct, calls the functions of the
 * rules it consists of and returns the parse tree of the construct.
 * pos_ is the index of the current token; match() checks the current token
 * and moves to the next one. On a syntax error a SyntaxException is thrown.
 *
 * To keep the tree readable, an expression rule that has a single operand
 * (no operators) returns the node of that operand instead of a new node:
 * "_a" is printed as a leaf, not as <arithmetic-expression>/<term>/_a.
 */
#include "parser.h"

namespace
{

// Thrown by the parser functions when the tokens do not match the grammar
struct SyntaxException
{
    size_t      position;   // index of the token where the error was found
    std::string message;
};

// How a token class is named in "expected ..." messages
std::string describe(TokenType type)
{
    switch (type)
    {
    case TokenType::StartProgram: return "'STARTPROGRAM'";
    case TokenType::Variable:     return "'VARIABLE'";
    case TokenType::StartBlok:    return "'STARTBLOK'";
    case TokenType::EndBlok:      return "'ENDBLOK'";
    case TokenType::Int4:         return "'INT_4'";
    case TokenType::Read:         return "'READ'";
    case TokenType::Write:        return "'WRITE'";
    case TokenType::If:           return "'IF'";
    case TokenType::Then:         return "'THEN'";
    case TokenType::Else:         return "'ELSE'";
    case TokenType::While:        return "'WHILE'";
    case TokenType::Do:           return "'DO'";
    case TokenType::Assign:       return "'->'";
    case TokenType::LBracket:     return "'('";
    case TokenType::RBracket:     return "')'";
    case TokenType::Semicolon:    return "';'";
    case TokenType::Comma:        return "','";
    case TokenType::Identifier:   return "an identifier";
    case TokenType::Number:       return "a number";
    case TokenType::EndOfFile:    return "end of file";
    default:                      return std::string("'") + tokenTypeName(type) + "'";
    }
}

bool isAddOperator(TokenType t)
{
    return t == TokenType::Add || t == TokenType::Sub;
}

bool isMulOperator(TokenType t)
{
    return t == TokenType::Mul || t == TokenType::Div || t == TokenType::Mod;
}

bool isComparisonOperator(TokenType t)
{
    return t == TokenType::Eq || t == TokenType::Ne || t == TokenType::Lt || t == TokenType::Gt;
}

class Parser
{
public:
    explicit Parser(const std::vector<Token>& tokens) : tokens_(tokens) {}

    // Parses the whole program; nothing may follow the final ENDBLOK
    ParseNode run()
    {
        ParseNode tree = program();
        if (peek() != TokenType::EndOfFile)
            fail("end of file after 'ENDBLOK'");
        return tree;
    }

private:
    // ---- helpers -----------------------------------------------------------

    // Class of the current token
    TokenType peek() const
    {
        return tokens_[pos_].type;
    }

    // Checks that the current token has the expected class and moves on.
    // Returns the token as a leaf of the parse tree.
    ParseNode match(TokenType expected)
    {
        if (peek() != expected)
            fail(describe(expected));
        return takeToken();
    }

    // Moves to the next token, returning the current one as a leaf
    ParseNode takeToken()
    {
        ParseNode leaf{ tokens_[pos_].lexeme, {} };
        if (tokens_[pos_].type != TokenType::EndOfFile)
            pos_++;
        return leaf;
    }

    // Reports a syntax error at the current token
    [[noreturn]] void fail(const std::string& expected) const
    {
        std::string found = peek() == TokenType::EndOfFile
            ? std::string("end of file")
            : "'" + tokens_[pos_].lexeme + "'";
        throw SyntaxException{ pos_, "expected " + expected + ", found " + found };
    }

    // ---- program structure -------------------------------------------------

    // program = 'STARTPROGRAM' declaration block
    ParseNode program()
    {
        ParseNode node{ "<program>", {} };
        node.children.push_back(match(TokenType::StartProgram));
        node.children.push_back(declaration());
        node.children.push_back(block());
        return node;
    }

    // declaration = 'VARIABLE' [ 'INT_4' variable-list ] ';'
    ParseNode declaration()
    {
        ParseNode node{ "<declaration>", {} };
        node.children.push_back(match(TokenType::Variable));
        if (peek() == TokenType::Int4)
        {
            node.children.push_back(takeToken());
            node.children.push_back(variableList());
        }
        else if (peek() != TokenType::Semicolon)
        {
            fail("'INT_4' or ';'");
        }
        node.children.push_back(match(TokenType::Semicolon));
        return node;
    }

    // variable-list = identifier { ',' identifier }
    ParseNode variableList()
    {
        ParseNode node{ "<variable-list>", {} };
        node.children.push_back(match(TokenType::Identifier));
        while (peek() == TokenType::Comma)
        {
            node.children.push_back(takeToken());
            node.children.push_back(match(TokenType::Identifier));
        }
        return node;
    }

    // block = 'STARTBLOK' statement ';' { statement ';' } 'ENDBLOK'
    ParseNode block()
    {
        ParseNode node{ "<block>", {} };
        node.children.push_back(match(TokenType::StartBlok));
        do
        {
            node.children.push_back(statement());
            node.children.push_back(match(TokenType::Semicolon));
        }
        while (peek() != TokenType::EndBlok && peek() != TokenType::EndOfFile);
        node.children.push_back(match(TokenType::EndBlok));
        return node;
    }

    // ---- statements ----------------------------------------------------------

    // statement = assignment | input | output | conditional | loop | block
    // The first token tells which statement it is.
    ParseNode statement()
    {
        switch (peek())
        {
        case TokenType::Identifier: return assignment();
        case TokenType::Read:       return input();
        case TokenType::Write:      return output();
        case TokenType::If:         return conditional();
        case TokenType::While:      return loop();
        case TokenType::StartBlok:  return block();
        default:
            fail("a statement (identifier, READ, WRITE, IF, WHILE or STARTBLOK)");
        }
    }

    // assignment = identifier '->' arithmetic-expression
    ParseNode assignment()
    {
        ParseNode node{ "<assignment>", {} };
        node.children.push_back(match(TokenType::Identifier));
        node.children.push_back(match(TokenType::Assign));
        node.children.push_back(arithmeticExpression());
        return node;
    }

    // input = 'READ' identifier
    ParseNode input()
    {
        ParseNode node{ "<input>", {} };
        node.children.push_back(match(TokenType::Read));
        node.children.push_back(match(TokenType::Identifier));
        return node;
    }

    // output = 'WRITE' arithmetic-expression
    ParseNode output()
    {
        ParseNode node{ "<output>", {} };
        node.children.push_back(match(TokenType::Write));
        node.children.push_back(arithmeticExpression());
        return node;
    }

    // conditional = 'IF' '(' logical-expression ')' 'THEN' statement [ 'ELSE' statement ]
    ParseNode conditional()
    {
        ParseNode node{ "<conditional>", {} };
        node.children.push_back(match(TokenType::If));
        node.children.push_back(match(TokenType::LBracket));
        node.children.push_back(logicalExpression());
        node.children.push_back(match(TokenType::RBracket));
        node.children.push_back(match(TokenType::Then));
        node.children.push_back(statement());
        if (peek() == TokenType::Else)     // ELSE belongs to the nearest IF
        {
            node.children.push_back(takeToken());
            node.children.push_back(statement());
        }
        return node;
    }

    // loop = 'WHILE' '(' logical-expression ')' 'DO' statement
    ParseNode loop()
    {
        ParseNode node{ "<loop>", {} };
        node.children.push_back(match(TokenType::While));
        node.children.push_back(match(TokenType::LBracket));
        node.children.push_back(logicalExpression());
        node.children.push_back(match(TokenType::RBracket));
        node.children.push_back(match(TokenType::Do));
        node.children.push_back(statement());
        return node;
    }

    // ---- arithmetic expressions ----------------------------------------------

    // arithmetic-expression = term { ( 'ADD' | 'SUB' ) term }
    ParseNode arithmeticExpression()
    {
        ParseNode first = term();
        if (!isAddOperator(peek()))
            return first;

        ParseNode node{ "<arithmetic-expression>", { first } };
        while (isAddOperator(peek()))
        {
            node.children.push_back(takeToken());
            node.children.push_back(term());
        }
        return node;
    }

    // term = factor { ( 'MUL' | 'DIV' | 'MOD' ) factor }
    ParseNode term()
    {
        ParseNode first = factor();
        if (!isMulOperator(peek()))
            return first;

        ParseNode node{ "<term>", { first } };
        while (isMulOperator(peek()))
        {
            node.children.push_back(takeToken());
            node.children.push_back(factor());
        }
        return node;
    }

    // factor = identifier | number | '(' arithmetic-expression ')'
    ParseNode factor()
    {
        if (peek() == TokenType::Identifier || peek() == TokenType::Number)
            return takeToken();

        if (peek() == TokenType::LBracket)
        {
            ParseNode node{ "<factor>", {} };
            node.children.push_back(takeToken());
            node.children.push_back(arithmeticExpression());
            node.children.push_back(match(TokenType::RBracket));
            return node;
        }

        fail("an operand (identifier, number or '(')");
    }

    // ---- logical expressions -------------------------------------------------

    // logical-expression = and-expression { '|' and-expression }
    ParseNode logicalExpression()
    {
        ParseNode first = andExpression();
        if (peek() != TokenType::Or)
            return first;

        ParseNode node{ "<logical-expression>", { first } };
        while (peek() == TokenType::Or)
        {
            node.children.push_back(takeToken());
            node.children.push_back(andExpression());
        }
        return node;
    }

    // and-expression = comparison { '&' comparison }
    ParseNode andExpression()
    {
        ParseNode first = comparison();
        if (peek() != TokenType::And)
            return first;

        ParseNode node{ "<and-expression>", { first } };
        while (peek() == TokenType::And)
        {
            node.children.push_back(takeToken());
            node.children.push_back(comparison());
        }
        return node;
    }

    // comparison = '!' '(' logical-expression ')'
    //            | '(' logical-expression ')'
    //            | relation
    ParseNode comparison()
    {
        if (peek() == TokenType::Not)
        {
            ParseNode node{ "<not>", {} };
            node.children.push_back(takeToken());
            node.children.push_back(match(TokenType::LBracket));
            node.children.push_back(logicalExpression());
            node.children.push_back(match(TokenType::RBracket));
            return node;
        }

        if (peek() != TokenType::LBracket)
            return relation();

        // '(' may open a logical expression "(_a EQ _b) & ..." or an arithmetic
        // one "(_a ADD _b) GT 1". Try the logical one first; on failure go back.
        const size_t saved = pos_;
        SyntaxException firstError{ 0, "" };
        bool firstFailed = false;
        try
        {
            ParseNode node{ "<group>", {} };
            node.children.push_back(takeToken());
            node.children.push_back(logicalExpression());
            node.children.push_back(match(TokenType::RBracket));

            // "(...) ADD ..." or "(...) GT ...": the parentheses were arithmetic
            if (!isAddOperator(peek()) && !isMulOperator(peek()) && !isComparisonOperator(peek()))
                return node;
        }
        catch (const SyntaxException& e)
        {
            firstError = e;
            firstFailed = true;
        }

        pos_ = saved;                        // backtrack
        try
        {
            return relation();
        }
        catch (const SyntaxException& e)
        {
            // report the error that got further into the program
            if (firstFailed && firstError.position > e.position)
                throw firstError;
            throw;
        }
    }

    // relation = arithmetic-expression comparison-operator arithmetic-expression
    ParseNode relation()
    {
        ParseNode node{ "<relation>", {} };
        node.children.push_back(arithmeticExpression());
        if (!isComparisonOperator(peek()))
            fail("a comparison operator (EQ, NE, LT, GT)");
        node.children.push_back(takeToken());
        node.children.push_back(arithmeticExpression());
        return node;
    }

    const std::vector<Token>& tokens_;  // token table from the lexical analyzer
    size_t                    pos_ = 0; // index of the current token
};

// Appends one node and its subtree to `out`
void formatNode(const ParseNode& node, const std::string& prefix, bool isLast,
                bool isRoot, std::string& out)
{
    if (isRoot)
        out += node.label + "\n";
    else
        out += prefix + (isLast ? "`-- " : "|-- ") + node.label + "\n";

    std::string childPrefix = isRoot ? "" : prefix + (isLast ? "    " : "|   ");
    for (size_t i = 0; i < node.children.size(); i++)
        formatNode(node.children[i], childPrefix, i + 1 == node.children.size(), false, out);
}

} // namespace

ParseResult parse(const std::vector<Token>& tokens)
{
    ParseResult result;
    if (tokens.empty() || tokens.back().type != TokenType::EndOfFile)
    {
        result.error.message = "internal error: the token table must end with EndOfFile";
        return result;
    }

    try
    {
        result.tree = Parser(tokens).run();
        result.success = true;
    }
    catch (const SyntaxException& e)
    {
        const Token& t = tokens[e.position];
        result.error.line = t.line;
        result.error.column = t.column;
        result.error.message = e.message;
    }
    return result;
}

std::string formatParseTree(const ParseNode& root)
{
    std::string out;
    formatNode(root, "", true, true, out);
    return out;
}
