#pragma once

#include <memory>
#include <string>
#include <variant>

template<class... Ts> struct overloaded : Ts... { using Ts::operator()...; };
template<class... Ts> overloaded(Ts...) -> overloaded<Ts...>;

enum class UnaryOp {Neg, Sin, Cos, Sqrt, Abs};
enum class BinaryOp {Add, Sub, Mul, Div, Pow};

struct ExprNode;
using ExprPtr = std::unique_ptr<ExprNode>;

struct NumberNode{
    double value;
};

struct VariableNode{
    std::string name;
};

struct UnaryOpNode{
    UnaryOp op;
    ExprPtr operand;
};

struct BinaryOpNode{
    BinaryOp op;
    ExprPtr left;
    ExprPtr right;
};

struct ExprNode{
    std::variant<NumberNode, VariableNode, UnaryOpNode, BinaryOpNode> data;
};

double evaluate(const ExprNode& node, double x, double y, double t);

ExprPtr make_number(double value);
ExprPtr make_variable(std::string name);
ExprPtr make_unary(UnaryOp op, ExprPtr operand);
ExprPtr make_binary(BinaryOp op, ExprPtr left, ExprPtr right);