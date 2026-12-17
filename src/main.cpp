#include <iostream>
#include <string>

#include "image.hpp"
#include "ast.hpp"
#include "lexer.hpp"
#include "parser.hpp"
#include "compiler.hpp"
#include "vm.hpp"
#include "benchmark.hpp"

BytecodeProgram build_shader(const std::string& src){
    ExprPtr ast = Parser(tokenize(src)).parse();
    ast = fold_constants(std::move(ast));
    return compile(ast);
}

int main(int argc, char* argv[]){
    try{
        bool benchmark_mode = false;

        std::string s1 = "0.5 + 0.5 * sin((x - 0.5) * (2.0 * 3.14159 * 6.0) + cos((y - 0.5) * (3.0 ^ 2 + 4.0 ^ 2)))";
        std::string s2 = "0.5 + 0.5 * cos(sqrt((x - 0.5)^2 + (y - 0.5)^2) * (10.0 * 4.0))";
        std::string s3 = "0.5 + 0.5 * sin((x + y) * (5.0 * 4.0))";

        for(int i=1; i<argc; i++){
            std::string arg = argv[i];
            if (arg == "--benchmark" || arg == "-b")
                benchmark_mode = true;
            else if (arg == "--r" && i + 1 < argc)
                s1 = argv[++i];
            else if (arg == "--g" && i + 1 < argc)
                s2 = argv[++i];
            else if (arg == "--b" && i + 1 < argc)
                s3 = argv[++i];
        }

        if (benchmark_mode) {
            BenchmarkResult res = run_benchmark(s1, s2, s3, 1280, 720);
            print_benchmark_report(res);
            return 0;
        }

        Image img(800, 800);

        BytecodeProgram prog_r = build_shader(s1);
        BytecodeProgram prog_g = build_shader(s2);
        BytecodeProgram prog_b = build_shader(s3);

        VirtualMachine vm;

        for(int y=0; y<img.height(); y++){
            for(int x=0; x<img.width(); x++){
                double u = static_cast<double>(x) / (img.width()-1);
                double v = static_cast<double>(y) / (img.height()-1);

                double r = vm.execute(prog_r, u, v, 0.0);
                double g = vm.execute(prog_g, u, v, 0.0);
                double b = vm.execute(prog_b, u, v, 0.0);

                img.set_pixel(x, y, Color{r, g, b});
            }
        }
        img.save_ppm("output/vm_shader.ppm");
        std::cout << "Saved output/vm_shader.ppm successfully!\n";
    }
    catch(const std::exception& e){
        std::cerr << "Shader Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}