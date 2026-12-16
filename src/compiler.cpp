#include "compiler.hpp"

#include <stdexcept>

ExprPtr fold_constants(ExprPtr node){
    if(!node) return nullptr;
    return std::visit(overloaded {
        [&](NumberNode&) -> ExprPtr {
            return std::move(node);
        },
        [&](VariableNode&) -> ExprPtr {
            return std::move(node);
        },
        [&](UnaryOpNode& u) -> ExprPtr {
            u.operand = fold_constants(std::move(u.operand));
            if(std::holds_alternative<NumberNode>(u.operand->data)){
                double folded_val = evaluate(*node, 0.0, 0.0, 0.0);
                return make_number(folded_val);
            }
            return std::move(node);
        },
        [&](BinaryOpNode& b) -> ExprPtr {
            b.left = fold_constants(std::move(b.left));
            b.right = fold_constants(std::move(b.right));
            if(std::holds_alternative<NumberNode>(b.left->data) && std::holds_alternative<NumberNode>(b.right->data)){
                double folded_val = evaluate(*node, 0.0, 0.0, 0.0);
                return make_number(folded_val);
            }
            return std::move(node);
        }
    }, node->data);
}

static void emit_node(const ExprNode& node, BytecodeProgram& prog, std::size_t& curr_depth){
    auto push_op = [&](OpCode op, double operand = 0.0) {
        prog.instructions.push_back(Instruction{op, operand});
    };

    std::visit(overloaded{
        [&](const NumberNode& n) {
            push_op(OpCode::PushConst, n.value);
            curr_depth++;
            if(curr_depth > prog.max_stack_depth)
                prog.max_stack_depth = curr_depth;
        },
        [&](const VariableNode& v) {
            if (v.name == "x")      push_op(OpCode::LoadX);
            else if (v.name == "y") push_op(OpCode::LoadY);
            else if (v.name == "t") push_op(OpCode::LoadT);
            else throw std::runtime_error("Unknown variable '" + v.name + "' during compilation");
            curr_depth++;
            if(curr_depth > prog.max_stack_depth)
                prog.max_stack_depth = curr_depth;
        },
        [&](const UnaryOpNode& u) {
            emit_node(*u.operand, prog, curr_depth);

            switch (u.op){
            case UnaryOp::Neg:  push_op(OpCode::Neg);  break;
            case UnaryOp::Sin:  push_op(OpCode::Sin);  break;
            case UnaryOp::Cos:  push_op(OpCode::Cos);  break;
            case UnaryOp::Sqrt: push_op(OpCode::Sqrt); break;
            case UnaryOp::Abs:  push_op(OpCode::Abs);  break;
            }
        },
        [&](const BinaryOpNode& b) {
            emit_node(*b.left, prog, curr_depth);
            emit_node(*b.right, prog, curr_depth);

            switch (b.op) {
                case BinaryOp::Add: push_op(OpCode::Add); break;
                case BinaryOp::Sub: push_op(OpCode::Sub); break;
                case BinaryOp::Mul: push_op(OpCode::Mul); break;
                case BinaryOp::Div: push_op(OpCode::Div); break;
                case BinaryOp::Pow: push_op(OpCode::Pow); break;
            }
            curr_depth--;
        }
    }, node.data);
}

BytecodeProgram compile(const ExprPtr& root){
    if (!root)
        throw std::runtime_error("Cannot compile null AST root");
    BytecodeProgram prog;
    std::size_t curr_depth = 0;
    emit_node(*root, prog, curr_depth);
    return prog;
}