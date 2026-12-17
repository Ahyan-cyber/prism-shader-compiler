#pragma once

#include <string>

struct BenchmarkResult{
    int width = 0;
    int height = 0;
    double ast_ms = 0.0;
    double vm_ms = 0.0;
    double max_abs_diff = 0.0;
};

BenchmarkResult run_benchmark(
    const std::string& expr_r,
    const std::string& expr_g,
    const std::string& expr_b,
    int width = 1280,
    int height = 720
);

void print_benchmark_report(const BenchmarkResult& res);