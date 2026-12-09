#pragma once

#include <string>
#include <vector>
#include <cstddef>

enum class TokenType {
    Number, Identifier, Plus, Minus, Star, Slash, Caret, LParen, RParen, EOI
};

struct Token
{
    TokenType type;
    std::string text;
    double num_val = 0.0;
    std::size_t position = 0;
};

std::vector<Token> tokenize(const std::string& source);