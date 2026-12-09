#include "parser.hpp"

#include <stdexcept>

Parser::Parser(const std::vector<Token>& tokens)
    : tokens_(tokens) {}

const Token& Parser::peek() const {
    if(current_ >= tokens_.size()) return tokens_.back();
    return tokens_[current_];
}

const Token& Parser::advance(){
    if(peek().type != TokenType::EOI){
        current_++;
        return tokens_[current_-1];
    }
    return peek();
}

bool Parser::match(TokenType type){
    if(peek().type == type){
        advance();
        return true;
    }
    return false;
}

ExprPtr Parser::parse_expression(){
    ExprPtr left = parse_term();
    while(peek().type == TokenType::Plus || peek().type == TokenType::Minus){
        Token op = advance();
        ExprPtr right = parse_term();
        BinaryOp bin_op = (op.type == TokenType::Plus) ? BinaryOp::Add : BinaryOp::Sub;
        left = make_binary(bin_op, std::move(left), std::move(right));
    }
    return left;
}

ExprPtr Parser::parse_term(){
    ExprPtr left = parse_power();
    while(peek().type == TokenType::Star || peek().type == TokenType::Slash){
        Token op = advance();
        ExprPtr right = parse_power();
        BinaryOp bin_op = (op.type == TokenType::Star) ? BinaryOp::Mul : BinaryOp::Div;
        left = make_binary(bin_op, std::move(left), std::move(right));
    }
    return left;
}

ExprPtr Parser::parse_power(){
    ExprPtr base = parse_unary();
    if(match(TokenType::Caret)){
        ExprPtr exp = parse_power();
        return make_binary(BinaryOp::Pow, std::move(base), std::move(exp));
    }
    return base;
}

ExprPtr Parser::parse_unary(){
    if(match(TokenType::Minus))
        return make_unary(UnaryOp::Neg, parse_unary());
    if(match(TokenType::Plus))
        return parse_unary();
    return parse_primary();
}

ExprPtr Parser::parse_primary(){
    if(peek().type == TokenType::Number)
        return make_number(advance().num_val);
    if(match(TokenType::LParen)){
        ExprPtr expr = parse_expression();
        if(!match(TokenType::RParen))
            throw std::runtime_error("Expected ')' at position " + std::to_string(peek().position));
        return expr;
    }
    if(peek().type == TokenType::Identifier){
        Token id = advance();
        if(match(TokenType::LParen)){
            ExprPtr arg = parse_expression();
            if(!match(TokenType::RParen))
                throw std::runtime_error("Expected ')' after function argument at position " + std::to_string(peek().position));
            if (id.text == "sin")
                return make_unary(UnaryOp::Sin,  std::move(arg));
            if (id.text == "cos")
                return make_unary(UnaryOp::Cos,  std::move(arg));
            if (id.text == "sqrt")
                return make_unary(UnaryOp::Sqrt, std::move(arg));
            if (id.text == "abs")
                return make_unary(UnaryOp::Abs,  std::move(arg));
            throw std::runtime_error("Unknown function '" + id.text + "' at position " + std::to_string(id.position));
        }
        return make_variable(id.text);
    }
    throw std::runtime_error("Unexpected token '" + peek().text + "' at position " + std::to_string(peek().position));
}

ExprPtr Parser::parse(){
    ExprPtr root = parse_expression();
    if(peek().type != TokenType::EOI)
        throw std::runtime_error("Unexpected trailing token '" + peek().text + "' at position " + std::to_string(peek().position));
    return root;
}