#include <lox/tokens.hpp>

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


std::ostream &operator << (std::ostream &os, const Token &t)
{
    os << "Token(" << t.type << "): " << t.lexeme;

    return os;
}

std::string to_string(const TokValue &value)
{
    return std::visit([](auto &&v) -> std::string {
            using T = std::decay_t<decltype(v)>;

            if constexpr (std::is_same_v<T, std::nullptr_t>)
                return "nil";
            else if constexpr (std::is_same_v<T, bool>)
                return v ? "true" : "false";
            else if constexpr (std::is_same_v<T, double>)
                return std::to_string(v);
            else if constexpr (std::is_same_v<T, std::string>)
                return v;
            else
                static_assert(false, "Unhandled variant type!");
            }, value);
}
