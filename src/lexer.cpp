#include "lexer.hpp"

#include <cctype>
#include <stdexcept>
#include <cstdlib>

std::vector<Token> tokenize(const std::string& source) {
    std::vector<Token> tokens;
    std::size_t i = 0;

    while (i < source.size()) {
        unsigned char uc = static_cast<unsigned char>(source[i]);
        if (std::isspace(uc)) {
            ++i;
            continue;
        }
        char c = source[i];
        if (std::isdigit(uc) || c == '.') {
            std::size_t start = i;
            bool seen_dot = false;
            while (i < source.size() && (std::isdigit(static_cast<unsigned char>(source[i])) || source[i] == '.')) {
                if (source[i] == '.') {
                    if (seen_dot)
                        throw std::runtime_error("Multiple decimal points at position " + std::to_string(i));
                    seen_dot = true;
                }
                ++i;
            }
            std::string text = source.substr(start, i - start);
            if (text == ".") throw std::runtime_error("Invalid '.' at position " + std::to_string(start));
            tokens.push_back(Token{TokenType::Number, text, std::stod(text), start});
        } else if (std::isalpha(uc) || c == '_') {
            std::size_t start = i;
            while (i < source.size() && (std::isalnum(static_cast<unsigned char>(source[i])) || source[i] == '_')) {
                ++i;
            }
            std::string text = source.substr(start, i - start);
            tokens.push_back(Token{TokenType::Identifier, text, 0.0, start});
        } else {
            switch (c) {
                case '+': tokens.push_back(Token{TokenType::Plus,   "+", 0.0, i}); break;
                case '-': tokens.push_back(Token{TokenType::Minus,  "-", 0.0, i}); break;
                case '*': tokens.push_back(Token{TokenType::Star,   "*", 0.0, i}); break;
                case '/': tokens.push_back(Token{TokenType::Slash,  "/", 0.0, i}); break;
                case '^': tokens.push_back(Token{TokenType::Caret,  "^", 0.0, i}); break;
                case '(': tokens.push_back(Token{TokenType::LParen, "(", 0.0, i}); break;
                case ')': tokens.push_back(Token{TokenType::RParen, ")", 0.0, i}); break;
                
                default:
                    throw std::runtime_error("Unexpected character '" + std::string(1, c) + "' at position " + std::to_string(i));
            }
            ++i;
        }
    }

    tokens.push_back(Token{TokenType::EOI, "", 0.0, source.size()});
    return tokens;
}