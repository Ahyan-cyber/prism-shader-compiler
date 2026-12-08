#include "ast.hpp"

#include <cmath>
#include <algorithm>

template<class... Ts> struct overloaded : Ts... { using Ts::operator()...; };
template<class... Ts> overloaded(Ts...) -> overloaded<Ts...>;

ExprPtr make_number(double value){
    return std::make_unique<ExprNode>(ExprNode{NumberNode{value}});
}

ExprPtr make_variable(std::string name){
    return std::make_unique<ExprNode>(ExprNode{VariableNode{name}});
}

ExprPtr make_unary(UnaryOp op, ExprPtr operand){
    return std::make_unique<ExprNode>(ExprNode{UnaryOpNode{op, std::move(operand)}});
}

ExprPtr make_binary(BinaryOp op, ExprPtr left, ExprPtr right){
    return std::make_unique<ExprNode>(ExprNode{BinaryOpNode{op, std::move(left), std::move(right)}});
}

double evaluate(const ExprNode& node, double x, double y, double t){
    return std::visit(overloaded{
        [](const NumberNode& n) -> double {
            return n.value;
        },
        [&](const VariableNode& v) -> double {
            if(v.name == "x") return x;
            if(v.name == "y") return y;
            if(v.name == "t") return t;
            return 0.0;
        },
        [&](const UnaryOpNode& u) -> double {
            double val = evaluate(*u.operand, x, y, t);

            switch (u.op){
            case UnaryOp::Neg : return -val;
            case UnaryOp::Sin : return std::sin(val);
            case UnaryOp::Cos : return std::cos(val);
            case UnaryOp::Sqrt: return std::sqrt(std::max(0.0, val));
            case UnaryOp::Abs : return std::abs(val);
            
            default:
                break;
            }
            return 0.0;
        },
        [&](const BinaryOpNode& b) -> double {
            double lhs = evaluate(*b.left, x, y, t);
            double rhs = evaluate(*b.right, x, y, t);

            switch (b.op){
            case BinaryOp::Add : return lhs + rhs;
            case BinaryOp::Sub : return lhs - rhs;
            case BinaryOp::Mul : return lhs * rhs;
            case BinaryOp::Div : return (std::abs(rhs) < 1e-9) ? 0.0 : (lhs / rhs);
            case BinaryOp::Pow :{
                double res = std::pow(lhs, rhs);
                return std::isfinite(res) ? res : 0.0;
            }
            default:
                break;
            }
            return 0.0;
        }
    }, node.data);
}