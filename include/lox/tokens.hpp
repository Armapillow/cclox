#pragma once

#include <iostream>
#include <variant>
#include <unordered_map>

enum class TokType {
    // Single char tokens
    LEFT_PAREN, RIGHT_PAREN, LEFT_BRACE, RIGHT_BRACE,
    COMMA, DOT, MINUS, PLUS, SEMICOLON, SLASH, STAR,

    // One or two character tokens
    BANG, BANG_EQUAL,
    EQUAL, EQUAL_EQUAL,
    GREATER, GREATER_EQUAL,
    LESS, LESS_EQUAL,

    // Literals
    IDENTIFIER, STRING, NUMBER,

    // Keywords,
    AND, CLASS, ELSE, FALSE, FUN, FOR, IF, NIL, OR,
    PRINT, RETURN, SUPER, THIS, TRUE, VAR, WHILE,

    TOKEOF
};

using TokValue = std::variant<std::nullptr_t, double, std::string, bool>;

class Token {
public:
    TokType type;
    std::string lexeme;
    TokValue value;
    int line;

    friend std::ostream &operator << (std::ostream &os, const Token &t);

    Token(TokType ty, std::string lex,  TokValue val, int l)
        : type(ty), lexeme(lex), value(val), line(l) {}

};

std::ostream &operator << (std::ostream &os, const TokType tok);
std::string to_string(const TokValue &value);

inline
std::unordered_map<std::string, TokType> keywords = {
    { "and", TokType::AND },
    { "class", TokType::CLASS },
    { "else", TokType::ELSE },
    { "false", TokType::FALSE },
    { "for", TokType::FOR },
    { "fun", TokType::FUN },
    { "if", TokType::IF },
    { "nil", TokType::NIL },
    { "or", TokType::OR },
    { "print", TokType::PRINT },
    { "return", TokType::RETURN },
    { "super", TokType::SUPER },
    { "this", TokType::THIS },
    { "true", TokType::TRUE },
    { "var", TokType::VAR },
    { "while", TokType::WHILE },
};

