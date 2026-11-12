/*
 * Course project: System Programming
 * Topic:   Development of a translator for the F20 programming language
 * Module:  lexer.cpp - lexical analyzer (finite-state machine)
 * Author:  Ivan Fedorchuk, group KI-301
 * Created: 2026-11-12
 *
 * The analyzer is a finite-state machine. Each loop iteration executes one
 * state; a state reads characters, builds the current token and chooses the
 * next state. The states are:
 *
 *   Start       - choose the state by the first character of a lexeme
 *   Keyword     - word that starts with a letter: keyword or word operator
 *   Identifier  - word that starts with '_': identifier
 *   Number      - digits: unsigned integer constant
 *   Minus       - '-': must be followed by '>' (assignment "->")
 *   Hash        - '#': must be followed by '*' (start of a comment)
 *   Comment     - skip everything up to "*#"
 *   Single      - one-character lexemes: ( ) ; , ! & |
 *   Another     - any other character: unknown lexeme
 *   Separators  - skip spaces, tabs and line breaks
 *   Finish      - store the finished token in the token table
 *   EndOfFile   - all characters are read; stop
 */
#include "lexer.h"

namespace
{

const int END = -1;   // value returned by peek() at the end of the text

// States of the finite-state machine
enum class State
{
    Start,
    Keyword,
    Identifier,
    Number,
    Minus,
    Hash,
    Comment,
    Single,
    Another,
    Separators,
    Finish,
    EndOfFile
};

bool isUpper(int ch) { return ch >= 'A' && ch <= 'Z'; }
bool isLower(int ch) { return ch >= 'a' && ch <= 'z'; }
bool isDigit(int ch) { return ch >= '0' && ch <= '9'; }

// Characters that may appear inside a word (keyword or identifier)
bool isWordChar(int ch) { return isUpper(ch) || isLower(ch) || isDigit(ch) || ch == '_'; }

// Bytes of non-ASCII characters (e.g. Cyrillic letters in UTF-8)
bool isNonAscii(int ch) { return ch >= 0x80; }

class Lexer
{
public:
    explicit Lexer(const std::string& source) : src_(source) {}

    LexResult run()
    {
        skipByteOrderMark();

        State state = State::Start;
        while (true)
        {
            switch (state)
            {
            // Start: look at the first character of the next lexeme
            case State::Start:
                beginToken();
                if (peek() == END)                       state = State::EndOfFile;
                else if (isUpper(peek()) || isLower(peek())) state = State::Keyword;
                else if (peek() == '_')                  state = State::Identifier;
                else if (isDigit(peek()))                state = State::Number;
                else if (peek() == '-')                  state = State::Minus;
                else if (peek() == '#')                  state = State::Hash;
                else if (isSeparator(peek()))            state = State::Separators;
                else if (isSingle(peek()))               state = State::Single;
                else                                     state = State::Another;
                break;

            // Keyword: read the whole word and look it up in the keyword table
            case State::Keyword:
            {
                readWord();
                TokenType type;
                if (findKeyword(token_.lexeme, type))
                    token_.type = type;
                else
                    fail("unknown word (keywords are uppercase, identifiers start with '_')");
                state = State::Finish;
                break;
            }

            // Identifier: '_' followed by 1..3 lowercase letters
            case State::Identifier:
                readWord();
                checkIdentifier();
                state = State::Finish;
                break;

            // Number: digits only, value must fit into INT_4
            case State::Number:
                readNumber();
                state = State::Finish;
                break;

            // Minus: only "->" is valid
            case State::Minus:
                take();                              // '-'
                if (peek() == '>')
                {
                    take();                          // '>'
                    token_.type = TokenType::Assign;
                }
                else
                {
                    fail("'-' is not an operator (use SUB; assignment is '->')");
                }
                state = State::Finish;
                break;

            // Hash: only "#*" (start of a comment) is valid
            case State::Hash:
                take();                              // '#'
                if (peek() == '*')
                {
                    take();                          // '*'
                    state = State::Comment;
                }
                else
                {
                    fail("'#' is valid only as the start of a comment \"#*\"");
                    state = State::Finish;
                }
                break;

            // Comment: skip everything up to "*#"
            case State::Comment:
                while (peek() != END && !(peek() == '*' && peekNext() == '#'))
                    skip();
                if (peek() == END)
                {
                    addError(token_, "unterminated comment (missing \"*#\")");
                    state = State::EndOfFile;
                }
                else
                {
                    skip();                          // '*'
                    skip();                          // '#'
                    state = State::Start;
                }
                break;

            // Single: one-character lexemes
            case State::Single:
                token_.type = singleType(peek());
                take();
                state = State::Finish;
                break;

            // Another: any character that cannot start a lexeme
            case State::Another:
                take();
                // keep all bytes of one non-ASCII character together
                while (isNonAscii(token_.lexeme[0] & 0xFF) && isNonAscii(peek()))
                    take();
                fail("unexpected character");
                state = State::Finish;
                break;

            // Separators: skip whitespace
            case State::Separators:
                skip();
                state = State::Start;
                break;

            // Finish: store the token and fill the identifier/constant tables
            case State::Finish:
                if (token_.type == TokenType::Identifier)
                    result_.identifiers.insert(token_.lexeme);
                else if (token_.type == TokenType::Number)
                    result_.constants.insert(token_.lexeme);
                result_.tokens.push_back(token_);
                state = State::Start;
                break;

            // EndOfFile: add the sentinel token and stop
            case State::EndOfFile:
                beginToken();
                token_.type = TokenType::EndOfFile;
                result_.tokens.push_back(token_);
                return result_;
            }
        }
    }

private:
    // ---- reading characters ------------------------------------------------

    // Current character, or END after the last one
    int peek() const
    {
        return pos_ < src_.size() ? static_cast<unsigned char>(src_[pos_]) : END;
    }

    // Character after the current one
    int peekNext() const
    {
        return pos_ + 1 < src_.size() ? static_cast<unsigned char>(src_[pos_ + 1]) : END;
    }

    // Move to the next character, keeping track of line and column
    void skip()
    {
        if (src_[pos_] == '\n')
        {
            line_++;
            column_ = 1;
        }
        else if ((static_cast<unsigned char>(src_[pos_]) & 0xC0) != 0x80)
        {
            column_++;   // UTF-8 continuation bytes do not start a new column
        }
        pos_++;
    }

    // Append the current character to the token text and move on
    void take()
    {
        token_.lexeme += src_[pos_];
        skip();
    }

    // UTF-8 files saved by Visual Studio may start with the bytes EF BB BF
    void skipByteOrderMark()
    {
        if (src_.compare(0, 3, "\xEF\xBB\xBF") == 0)
            pos_ = 3;
    }

    // ---- building tokens ---------------------------------------------------

    void beginToken()
    {
        token_ = Token();
        token_.line = line_;
        token_.column = column_;
    }

    void readWord()
    {
        while (isWordChar(peek()))
            take();
    }

    void checkIdentifier()
    {
        const std::string& s = token_.lexeme;
        if (s.size() < 2)
        {
            fail("identifier must have at least one letter after '_'");
            return;
        }
        if (static_cast<int>(s.size()) > MAX_IDENTIFIER_LENGTH)
        {
            fail("identifier is longer than " + std::to_string(MAX_IDENTIFIER_LENGTH) + " characters");
            return;
        }
        for (size_t i = 1; i < s.size(); i++)
        {
            if (!isLower(static_cast<unsigned char>(s[i])))
            {
                fail("identifier may contain only lowercase letters after '_'");
                return;
            }
        }
        token_.type = TokenType::Identifier;
    }

    void readNumber()
    {
        long long value = 0;
        bool overflow = false;
        while (isDigit(peek()))
        {
            value = value * 10 + (peek() - '0');
            if (value > MAX_INT4_VALUE)
            {
                overflow = true;
                value = MAX_INT4_VALUE;      // keep the value bounded while reading
            }
            take();
        }

        if (isWordChar(peek()))              // e.g. "12ab" - letters glued to digits
        {
            readWord();
            fail("invalid number");
        }
        else if (overflow)
        {
            fail("constant is out of the INT_4 range (max 2147483647)");
        }
        else
        {
            token_.type = TokenType::Number;
            token_.value = static_cast<int>(value);
        }
    }

    // Marks the current token as Unknown and records an error
    void fail(const std::string& message)
    {
        token_.type = TokenType::Unknown;
        addError(token_, message);
    }

    void addError(const Token& t, const std::string& message)
    {
        result_.errors.push_back({ t.line, t.column, t.lexeme, message });
    }

    static bool isSeparator(int ch)
    {
        return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
    }

    static bool isSingle(int ch)
    {
        return ch == '(' || ch == ')' || ch == ';' || ch == ',' ||
               ch == '!' || ch == '&' || ch == '|';
    }

    static TokenType singleType(int ch)
    {
        switch (ch)
        {
        case '(': return TokenType::LBracket;
        case ')': return TokenType::RBracket;
        case ';': return TokenType::Semicolon;
        case ',': return TokenType::Comma;
        case '!': return TokenType::Not;
        case '&': return TokenType::And;
        default:  return TokenType::Or;      // '|'
        }
    }

    const std::string& src_;     // source text
    size_t             pos_ = 0; // index of the current character
    int                line_ = 1;
    int                column_ = 1;
    Token              token_;   // token being built
    LexResult          result_;
};

} // namespace

LexResult tokenize(const std::string& source)
{
    return Lexer(source).run();
}
