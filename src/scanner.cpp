#include <lox/tokens.hpp>
#include <lox/scanner.hpp>
#include <lox.hpp>

#include <vector>

#include <cctype>

Scanner::Scanner(std::string src)
    : source(src) {}

std::vector<Token> Scanner::scanTokens()
{
    while (!isAtEnd()) {
        // We are at the beginning of the next lexeme
        start = current;
        scanToken();
    }

    tokens.push_back({TokType::TOKEOF, "", nullptr, line});
    return tokens;
}


bool Scanner::isAtEnd()
{
    return current >= static_cast<int>(source.length());
}

char Scanner::advance()
{
    return source[current++];
}

bool Scanner::match(char expected)
{
    if (isAtEnd()) return false;
    if (source[current] != expected) return false;

        current++;
        return true;
}

char Scanner::peek()
{
    if (isAtEnd()) return '\0';
    return source[current];
}

char Scanner::peekNext()
{
    if (current+1 >= static_cast<int>(source.length())) return '\0';
    return source[current+1];
}

void Scanner::addToken(TokType type)
{
    addToken(type, nullptr);
}

void Scanner::addToken(TokType type, TokValue value)
{
    std::string text = source.substr(start, current - start);
    tokens.push_back({type, text, value, line});
}

void Scanner::string()
{
    while (peek() != '"' && !isAtEnd()) {
        if (peek() == '\n') line++;
        advance();
    }

    if (isAtEnd()) {
        Lox::error(line, "Unterminated string.");
        return;
    }

    advance(); // closing "

    std::string temp = source.substr(start+1, current - start - 2);
    addToken(TokType::STRING, temp);
}
    
void Scanner::number()
{
    while (isdigit(peek())) advance();

    if (peek() == '.' && isdigit(peekNext())) {
        // consume the '.'
        advance();

        while (isdigit(peek())) advance();
    }

    addToken(TokType::NUMBER, std::stod(source.substr(start, current - start)));
}

bool Scanner::isAlphaNumeric(char c)
{
    return isalpha(c) || isdigit(c) || c == '_';
}

void Scanner::identifier()
{
    while (isAlphaNumeric(peek())) advance();

    std::string text = source.substr(start, current - start);
    TokType type = TokType::IDENTIFIER;
    auto it = keywords.find(text);
    if (it != keywords.end()) type = it->second;

    addToken(type);
}

void Scanner::scanToken()
{
    char c = advance();
    switch (c) {
        case '(': addToken(TokType::LEFT_PAREN); break;
        case ')': addToken(TokType::RIGHT_PAREN); break;
        case '{': addToken(TokType::LEFT_BRACE); break;
        case '}': addToken(TokType::RIGHT_BRACE); break;
        case ',': addToken(TokType::COMMA); break;
        case '.': addToken(TokType::DOT); break;
        case '-': addToken(TokType::MINUS); break;
        case '+': addToken(TokType::PLUS); break;
        case ';': addToken(TokType::SEMICOLON); break;
        case '*': addToken(TokType::STAR); break;
        case '!':
                  addToken(match('=') ? TokType::BANG_EQUAL : TokType::BANG);
                  break;
        case '=':
                  addToken(match('=') ? TokType::EQUAL_EQUAL : TokType::EQUAL);
                  break;
        case '<':
                  addToken(match('=') ? TokType::LESS_EQUAL : TokType::LESS);
                  break;
        case '>':
                  addToken(match('=') ? TokType::GREATER_EQUAL : TokType::GREATER);
                  break;
        case '/': {
                      if (match('/')) {
                          while (peek() != '\n' && !isAtEnd())
                              advance();
                      } else if (match('*')) {
                          int slash_count = 1, star_count = 1;

                          while (slash_count != 0 && star_count != 0) {
                              if (peek() == '\n') line++;
                              if (isAtEnd()) {
                                  Lox::error(line, "Unfinished comment");
                                  ::exit(56); // TODO: what is the right number here?
                              }
                              if (peek() == '/' && peekNext() == '*') {
                                  slash_count++; star_count++;
                              }
                              else if (peek() == '*' && peekNext() == '/') {
                                  slash_count--; star_count--;
                              }
                              advance();
                          }

                          advance(); // consume '*';
                          advance(); // consume '/';
                      } else
                          addToken(TokType::SLASH);
                      break;
                  }
        case ' ':
        case '\t':
        case '\r':
                  break;
        case '\n':
                  line++;
                  break;

        case '"': string(); break;

        default: {
                     if (isdigit(c)) {
                         number();
                     } else if (isalpha(c)) {
                         identifier();
                     } else {
                         Lox::error(line, "Unexpected character.");
                     }
                     break;
                 }
    }
}
