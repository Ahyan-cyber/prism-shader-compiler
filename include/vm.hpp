#pragma once

#include "compiler.hpp"

#include <cstddef>
#include <vector>

class VirtualMachine {
private:
    std::vector<double> stack_;

public:
    VirtualMachine() = default;
    double execute(const BytecodeProgram& program, double x, double y, double t);
};