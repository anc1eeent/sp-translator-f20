/*
 * Course project: System Programming
 * Topic:   Development of a translator for the F20 programming language
 * Module:  token.cpp - printable names of token classes
 * Author:  Ivan Fedorchuk, group KI-301
 * Created: 2026-11-12
 */
#include "token.h"

 // Returns the name of a token class (for the token table and error messages)
const char* tokenTypeName(TokenType type)
{
    switch (type)
    {
    case TokenType::StartProgram: return "StartProgram";
    case TokenType::Variable:     return "Variable";
    case TokenType::StartBlok:    return "StartBlok";
    case TokenType::EndBlok:      return "EndBlok";
    case TokenType::Int4:         return "Int4";
    case TokenType::Read:         return "Read";
    case TokenType::Write:        return "Write";
    case TokenType::If:           return "If";
    case TokenType::Then:         return "Then";
    case TokenType::Else:         return "Else";
    case TokenType::While:        return "While";
    case TokenType::Do:           return "Do";
    case TokenType::Add:          return "Add";
    case TokenType::Sub:          return "Sub";
    case TokenType::Mul:          return "Mul";
    case TokenType::Div:          return "Div";
    case TokenType::Mod:          return "Mod";
    case TokenType::Eq:           return "Eq";
    case TokenType::Ne:           return "Ne";
    case TokenType::Lt:           return "Lt";
    case TokenType::Gt:           return "Gt";
    case TokenType::Not:          return "Not";
    case TokenType::And:          return "And";
    case TokenType::Or:           return "Or";
    case TokenType::Assign:       return "Assign";
    case TokenType::Identifier:   return "Identifier";
    case TokenType::Number:       return "Number";
    case TokenType::LBracket:     return "LBracket";
    case TokenType::RBracket:     return "RBracket";
    case TokenType::Semicolon:    return "Semicolon";
    case TokenType::Comma:        return "Comma";
    case TokenType::Unknown:      return "Unknown";
    case TokenType::EndOfFile:    return "EndOfFile";
    }
    return "?";
}