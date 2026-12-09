#include <iostream>

#include "image.hpp"
#include "ast.hpp"
#include "lexer.hpp"
#include "parser.hpp"

ExprPtr compile_expr(const std::string& src){
    return Parser(tokenize(src)).parse();
}

int main(){
    try{
        Image img(400, 200);

        auto expr_r = compile_expr("0.5 + 0.5 * sin(x * 20.0 + y * 10.0)");
        auto expr_g = compile_expr("0.5 + 0.5 * cos(sqrt((x - 0.5)^2 + (y - 0.5)^2) * 35.0)");
        auto expr_b = compile_expr("abs(x - y)");

        for(int y=0; y<img.height(); y++){
            for(int x=0; x<img.width(); x++){
                double u = static_cast<double>(x) / (img.width()-1);
                double v = static_cast<double>(y) / (img.height()-1);

                double r = evaluate(*expr_r, u, v, 0.0);
                double g = evaluate(*expr_g, u, v, 0.0);
                double b = evaluate(*expr_b, u, v, 0.0);

                img.set_pixel(x, y, Color{r, g, b});
            }
        }
        img.save_ppm("output/parsed_shader.ppm");
    }
    catch(const std::exception& e){
        std::cerr << "Shader Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}