#include "vm.hpp"

#include <algorithm>
#include <cmath>

double VirtualMachine::execute(const BytecodeProgram& program, double x, double y, double t){
    if(stack_.size() < program.max_stack_depth)
        stack_.resize(program.max_stack_depth);
    
    std::size_t sp = 0;
    for(const Instruction& instr : program.instructions){
        switch (instr.op){
            case OpCode::PushConst : stack_[sp++] = instr.operand; break;

            case OpCode::LoadX : stack_[sp++] = x; break;
            case OpCode::LoadY : stack_[sp++] = y; break;
            case OpCode::LoadT : stack_[sp++] = t; break;

            case OpCode::Neg : {
                double val = stack_[sp-1];
                stack_[sp-1] = -val;
                break;
            }
            case OpCode::Sin : {
                double val = stack_[sp-1];
                stack_[sp-1] = std::sin(val);
                break;
            }
            case OpCode::Cos : {
                double val = stack_[sp-1];
                stack_[sp-1] = std::cos(val);
                break;
            }
            case OpCode::Sqrt : {
                double val = stack_[sp-1];
                stack_[sp-1] = std::sqrt(std::max(0.0, val));
                break;
            }
            case OpCode::Abs : {
                double val = stack_[sp-1];
                stack_[sp-1] = std::abs(val);
                break;
            }

            case OpCode::Add : {
                double rhs = stack_[--sp];
                double lhs = stack_[sp-1];
                stack_[sp-1] = lhs + rhs;
                break;
            }
            case OpCode::Sub : {
                double rhs = stack_[--sp];
                double lhs = stack_[sp-1];
                stack_[sp-1] = lhs - rhs;
                break;
            }
            case OpCode::Mul : {
                double rhs = stack_[--sp];
                double lhs = stack_[sp-1];
                stack_[sp-1] = lhs * rhs;
                break;
            }
            case OpCode::Div : {
                double rhs = stack_[--sp];
                double lhs = stack_[sp-1];
                stack_[sp-1] = (std::abs(rhs) < 1e-9) ? 0.0 : (lhs / rhs);
                break;
            }
            case OpCode::Pow : {
                double rhs = stack_[--sp];
                double lhs = stack_[sp-1];
                double res = std::pow(lhs, rhs);
                stack_[sp-1] = std::isfinite(res) ? res : 0.0;
                break;
            }
        }
    }
    return (sp > 0) ? stack_[0] : 0.0;
}