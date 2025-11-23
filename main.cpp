#include <lox/tokens.hpp>
#include <lox/scanner.hpp>
#include <lox.hpp>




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

int main(int argc, char **argv)
{
    Lox::main(argc, argv);

    return 0;
}
