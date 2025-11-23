#pragma once

#include <lox/tokens.hpp>
#include <lox.hpp>

#include <vector>

class Scanner {
    std::string source;
    std::vector<Token> tokens = {};
    int start = 0;
    int current = 0;
    int line = 1;

    bool isAtEnd();
    char advance();
    bool match(char expected);

    char peek();
    char peekNext();
    void addToken(TokType type);
    void addToken(TokType type, TokValue value);
    void string();
    void number();
    bool isAlphaNumeric(char c);
    void identifier();
    void scanToken();

public:
    Scanner(std::string src);

    std::vector<Token> scanTokens();
};

