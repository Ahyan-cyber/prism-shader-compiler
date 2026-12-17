#include "benchmark.hpp"
#include "ast.hpp"
#include "lexer.hpp"
#include "parser.hpp"
#include "compiler.hpp"
#include "vm.hpp"

#include <chrono>
#include <cmath>
#include <iomanip>
#include <iostream>

BenchmarkResult run_benchmark(const std::string& expr_r, const std::string& expr_g, const std::string& expr_b, int width, int height){
    ExprPtr ast_r = Parser(tokenize(expr_r)).parse();
    ExprPtr ast_g = Parser(tokenize(expr_g)).parse();
    ExprPtr ast_b = Parser(tokenize(expr_b)).parse();

    double ast_checksum = 0.0;
    auto ta0 = std::chrono::steady_clock::now();

    for(int y=0; y<height; y++){
        for(int x=0; x<width; x++){
            double u = static_cast<double>(x) / (width - 1);
            double v = static_cast<double>(y) / (height - 1);

            double r = evaluate(*ast_r, u, v, 0.0);
            double g = evaluate(*ast_g, u, v, 0.0);
            double b = evaluate(*ast_b, u, v, 0.0);

            ast_checksum += r+g+b;
        }
    }

    auto ta1 = std::chrono::steady_clock::now();

    BytecodeProgram prog_r = compile(fold_constants(Parser(tokenize(expr_r)).parse()));
    BytecodeProgram prog_g = compile(fold_constants(Parser(tokenize(expr_g)).parse()));
    BytecodeProgram prog_b = compile(fold_constants(Parser(tokenize(expr_b)).parse()));

    VirtualMachine vm;

    double vm_checksum = 0.0;
    auto tv0 = std::chrono::steady_clock::now();

    for(int y=0; y<height; y++){
        for(int x=0; x<width; x++){
            double u = static_cast<double>(x) / (width - 1);
            double v = static_cast<double>(y) / (height - 1);

            double r = vm.execute(prog_r, u, v, 0.0);
            double g = vm.execute(prog_g, u, v, 0.0);
            double b = vm.execute(prog_b, u, v, 0.0);

            vm_checksum += r+g+b;
        }
    }
    auto tv1 = std::chrono::steady_clock::now();

    BenchmarkResult res;
    res.width = width;
    res.height = height;
    res.ast_ms = std::chrono::duration<double, std::milli>(ta1 - ta0).count();
    res.vm_ms = std::chrono::duration<double, std::milli>(tv1 - tv0).count();
    res.max_abs_diff = std::abs(vm_checksum - ast_checksum);
    return res;
}

void print_benchmark_report(const BenchmarkResult& res){
    double total_evals = static_cast<double>(res.width) * res.height * 3.0;
    double ast_mevals_per_sec = (total_evals / 1e6) / (res.ast_ms / 1000);
    double vm_mevals_per_sec = (total_evals / 1e6) / (res.vm_ms / 1000);
    double speed_up_ratio = (res.vm_ms > 1e-9) ? res.ast_ms / res.vm_ms : 0.0;

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\n=== Shader Engine Benchmark (" << res.width << "x" << res.height
              << " | " << (total_evals / 1e6) << "M channel evals) ===\n";
    std::cout << "AST Tree-Walk : " << res.ast_ms << " ms  (" << ast_mevals_per_sec << " MEvals/s)\n";
    std::cout << "Bytecode VM   : " << res.vm_ms  << " ms  (" << vm_mevals_per_sec  << " MEvals/s)\n";
    std::cout << "Speedup       : " << speed_up_ratio << "x\n";
    std::cout << std::scientific << std::setprecision(3);
    std::cout << "Checksum Diff : " << res.max_abs_diff << "\n";
}