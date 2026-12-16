#pragma once

#include "ast.hpp"

#include <cstddef>
#include <vector>

ExprPtr fold_constants(ExprPtr node);

enum class OpCode {PushConst, LoadX, LoadY, LoadT, Neg, Sin, Cos, Sqrt, Abs, Add, Sub, Mul, Div, Pow};

struct Instruction {
    OpCode op;
    double operand = 0.0;
};

struct BytecodeProgram {
    std::vector<Instruction> instructions;
    std::size_t max_stack_depth = 0;
};

BytecodeProgram compile(const ExprPtr& root);