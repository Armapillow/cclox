#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <variant>
#include <vector>
#include <unordered_map>

#include <cstdlib>
#include <cctype>

using TokValue = std::variant<std::nullptr_t, double, std::string, bool>;

std::string to_string(const TokValue &value)
{
    return std::visit([](auto &&v) -> std::string {
            using T = std::decay_t<decltype(v)>;

            if constexpr (std::is_same_v<T, std::nullptr_t>) return "nil";
            else if constexpr (std::is_same_v<T, bool>)
                return v ? "true" : "false";
            else if constexpr (std::is_same_v<T, double>) return std::to_string(v);
            else if constexpr (std::is_same_v<T, std::string>) return v;
            else
                static_assert(false, "Unhandled variant type!");
            }, value);
}

static bool hadError = false;
class Lox {
    static void run(std::string &source);
    static void report(int line, std::string where, std::string message);
    static void runPrompt(void);
    static void runFile(std::filesystem::path filePath);

public:
    static void error(int line, std::string message);
    static void main(int argc, char **argv);
};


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

std::ostream &operator << (std::ostream &os, const TokType tok)
{
    switch (tok) {
        case TokType::TOKEOF: os << "EOF"; break;
        case TokType::AND:  case TokType::CLASS: case TokType::ELSE:   case TokType::FALSE:
        case TokType::FUN:  case TokType::FOR:   case TokType::IF:     case TokType::NIL:
        case TokType::OR:   case TokType::PRINT: case TokType::RETURN: case TokType::SUPER:
        case TokType::THIS: case TokType::TRUE:  case TokType::VAR:    case TokType::WHILE:
             os << "Keyword"; break;
        case TokType::IDENTIFIER:
             os << "Identifier"; break;
        case TokType::STRING: os << "String"; break;
        case TokType::NUMBER: os << "Number"; break;
        case TokType::BANG: os << "Bang"; break;
        case TokType::BANG_EQUAL: os << "Not equal"; break;
        case TokType::EQUAL: os << "Equal"; break;
        case TokType::EQUAL_EQUAL: os << "Equal Equal"; break;
        case TokType::GREATER: os << "Greater"; break;
        case TokType::GREATER_EQUAL: os << "Greater equal"; break;
        case TokType::LESS: os << "Less"; break;
        case TokType::LESS_EQUAL: os << "Less equal"; break;
        case TokType::LEFT_PAREN: os << "Left paren"; break;
        case TokType::RIGHT_PAREN: os << "Right paren"; break;
        case TokType::LEFT_BRACE: os << "Left brace"; break;
        case TokType::RIGHT_BRACE: os << "Right brace"; break;
        case TokType::COMMA: os << "Comma"; break;
        case TokType::DOT: os << "Dot"; break;
        case TokType::MINUS: os << "Minus"; break;
        case TokType::PLUS: os << "Plus"; break;
        case TokType::SEMICOLON: os << "Semicolon"; break;
        case TokType::SLASH: os << "Slash"; break;
        case TokType::STAR: os << "Star"; break;
        default: {
            os << "TODO";
            break;
        }
    }

    return os;
}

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

std::ostream &operator << (std::ostream &os, const Token &t)
{
    os << "Token(" << t.type << "): " << t.lexeme;

    return os;
}

class Scanner {
    std::string source;
    std::vector<Token> tokens = {};
    int start = 0;
    int current = 0;
    int line = 1;

    bool isAtEnd() { return current >= static_cast<int>(source.length()); }

    char advance() { return source[current++]; }

    bool match(char expected)
    {
        if (isAtEnd()) return false;
        if (source[current] != expected) return false;

        current++;
        return true;
    }

    char peek()
    {
        if (isAtEnd()) return '\0';
        return source[current];
    }

    char peekNext()
    {
        if (current+1 >= static_cast<int>(source.length())) return '\0';
        return source[current+1];
    }

    void addToken(TokType type)
    {
        addToken(type, nullptr);
    }

    void addToken(TokType type, TokValue value)
    {
        std::string text = source.substr(start, current - start);
        tokens.push_back({type, text, value, line});
    }

    void string()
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
    
    void number() {
        while (isdigit(peek())) advance();

        if (peek() == '.' && isdigit(peekNext())) {
            // consume the '.'
            advance();

            while (isdigit(peek())) advance();
        }

        addToken(TokType::NUMBER, std::stod(source.substr(start, current - start)));
    }

    bool isAlphaNumeric(char c)
    {
        return isalpha(c) || isdigit(c) || c == '_';
    }

    void identifier()
    {
        while (isAlphaNumeric(peek())) advance();

        std::string text = source.substr(start, current - start);
        TokType type = TokType::IDENTIFIER;
        auto it = keywords.find(text);
        if (it != keywords.end()) type = it->second;

        addToken(type);
    }

    void scanToken()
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

public:
    Scanner(std::string src)
        : source(src) {}

    std::vector<Token> scanTokens()
    {
        while (!isAtEnd()) {
            // We are at the beginning of the next lexeme
            start = current;
            scanToken();
        }

        tokens.push_back({TokType::TOKEOF, "", nullptr, line});
        return tokens;
    }

};

class Binary;
class Grouping;
class Unary;
class Literal;

class Expr {
public:
    // Visitor interface
    struct Visitor {
        virtual ~Visitor() = default;

        virtual void visitBinaryExpr(Binary &expr) = 0;
        virtual void visitGroupingExpr(Grouping &expr) = 0;
        virtual void visitUnaryExpr(Unary &expr) = 0;
        virtual void visitLiteralExpr(Literal &expr) = 0;
    };

    virtual void accept(Visitor &visitor) = 0;

    virtual ~Expr() = default;
};

class Binary : public Expr {
public:
    std::unique_ptr<Expr> left;
    Token operator_;
    std::unique_ptr<Expr> right;

    Binary(std::unique_ptr<Expr> l, Token op, std::unique_ptr<Expr> r)
        : left(std::move(l)), operator_(op), right(std::move(r)) {}

    void accept(Visitor &visitor) override
    {
        visitor.visitBinaryExpr(*this);
    }
};

class Grouping : public Expr {
public:
    std::unique_ptr<Expr> expr;

    Grouping(std::unique_ptr<Expr> e)
        : expr(std::move(e)) {}

    void accept(Visitor &visitor) override
    {
        visitor.visitGroupingExpr(*this);
    }
};

class Literal : public Expr {
public:
    TokValue value;

    Literal(TokValue val)
        : value(val) {}

    void accept(Visitor &visitor) override
    {
        visitor.visitLiteralExpr(*this);
    }
};

class Unary : public Expr {
public:
    Token operator_;
    std::unique_ptr<Expr> right;

    Unary(Token op, std::unique_ptr<Expr> r)
        : operator_(op), right(std::move(r)) {}

    void accept(Visitor &visitor) override
    {
        visitor.visitUnaryExpr(*this);
    }
};

class AstPrinter : public Expr::Visitor {
public:
    std::string result;

    std::string print(const Expr &expr)
    {
        const_cast<Expr &>(expr).accept(*this);
        return result;
    }

    std::string parenthesize(const std::string &name, Expr &a)
    {
        return "(" + name + " " + print(a) + ")";
    }

    std::string parenthesize(const std::string &name, Expr &a, Expr &b)
    {
        return "(" + name + " " + print(a) + " " + print(b) + ")";
    }

    // Visitor functions
    void visitBinaryExpr(Binary &expr) override
    {
        result = parenthesize(expr.operator_.lexeme, *expr.left, *expr.right);
    }

    void visitGroupingExpr(Grouping &expr) override
    {
        result = parenthesize("group", *expr.expr);
    }

    void visitLiteralExpr(Literal &expr) override
    {
        if (std::holds_alternative<std::nullptr_t>(expr.value))
            result = "nil";
        result = to_string(expr.value);
    }

    void visitUnaryExpr(Unary &expr) override
    {
        result = parenthesize(expr.operator_.lexeme, *expr.right);
    }

};

void Lox::error(int line, std::string message)
{
    report(line, "", message);
}

void Lox::report(int line, std::string where, std::string message)
{
    std::cerr << "[line " << line << "] Error" << where
              << ": " << message << std::endl;
}

void Lox::runFile(std::filesystem::path filePath)
{
    std::vector<char> bytes;

    std::ifstream in(std::move(filePath));
    in.seekg(0, std::ios::end);
    unsigned size = in.tellg();
    in.seekg(0, std::ios::beg);

    bytes.resize(size);
    // TODO: error handling
    in.read(bytes.data(), size);

    std::string temp = std::string(bytes.begin(), bytes.end());
    run(temp);
    if (hadError) ::exit(65);
    
}
void Lox::runPrompt(void)
{
    std::string input;

    while (true) {
        std::cout << "> ";
        getline(std::cin, input);
        if (input == "") break;

        run(input);
        hadError = false;
    }
}

void Lox::run(std::string &source)
{
    Scanner scanner = Scanner(source);
    std::vector<Token> tokens  = scanner.scanTokens();

    for (Token tok : tokens)
        std::cout << tok << "\n";
}

void Lox::main(int argc, char **argv)
{
    if (argc > 2) {
        std::cout << "Usage: cclox [script]\n";
        ::exit(64);
    } else if (argc == 2) {
        runFile(argv[1]);
    } else {
        runPrompt();
    }
}

int main(int argc, char **argv)
{
    Lox::main(argc, argv);

    return 0;
}
