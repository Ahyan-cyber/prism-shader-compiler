#include <iostream>

#include "image.hpp"
#include "ast.hpp"
#include "lexer.hpp"
#include "parser.hpp"
#include "compiler.hpp"
#include "vm.hpp"

BytecodeProgram build_shader(const std::string& src){
    ExprPtr ast = Parser(tokenize(src)).parse();
    ast = fold_constants(std::move(ast));
    return compile(ast);
}

int main(){
    try{
        Image img(800, 800);

        // std::string s1, s2, s3;
        // std::cout << "Enter R formula: ";
        // std::getline(std::cin, s1);
        // std::cout << "Enter G formula: ";
        // std::getline(std::cin, s2);
        // std::cout << "Enter B formula: ";
        // std::getline(std::cin, s3);

        std::string s1 = "0.5 + 0.5 * sin(x * 25.0 + cos(y * 15.0) * 3.0)";
        std::string s2 = "0.5 + 0.5 * cos(sqrt((x - 0.5)^2 + (y - 0.5)^2) * 40.0)";
        std::string s3 = "0.5 + 0.5 * sin((x + y) * 20.0)";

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