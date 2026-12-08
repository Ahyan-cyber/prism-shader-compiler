#include <iostream>
#include "image.hpp"
#include "ast.hpp"

int main(){
    Image img(400, 200);

    auto exp_r = make_binary(BinaryOp::Add,
        make_number(0.5),
        make_binary(BinaryOp::Mul,
            make_number(0.5),
            make_unary(UnaryOp::Sin,
                make_binary(BinaryOp::Add,
                    make_binary(BinaryOp::Mul, make_variable("x"), make_number(20.0)),
                    make_binary(BinaryOp::Mul, make_variable("y"), make_number(10.0))))));

    for(int y=0; y<img.height(); y++){
        for(int x=0; x<img.width(); x++){
            double u = static_cast<double>(x) / (img.width()-1);
            double v = static_cast<double>(y) / (img.height()-1);
            double r = evaluate(*exp_r, u, v, 0.0);
            Color color = {r, v, 0.25};
            img.set_pixel(x, y, color);
        }
    }
    img.save_ppm("output/ast_wave.ppm");
    return 0;
}