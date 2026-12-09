#pragma once

#include "ast.hpp"
#include "lexer.hpp"

#include <vector>

class Parser{
private:
    const std::vector<Token>& tokens_;
    std::size_t current_ = 0;
    const Token& peek() const;
    const Token& advance();
    bool match(TokenType type);

    ExprPtr parse_expression(); // (+, -)
    ExprPtr parse_term();       // (*, /)
    ExprPtr parse_power();      // (^)
    ExprPtr parse_unary();      // (unary -)
    ExprPtr parse_primary();    // (numbers, variables, sin/cos/sqrt/abs calls, and (...))
public:
    explicit Parser(const std::vector<Token>& tokens);
    ExprPtr parse();
};