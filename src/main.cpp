#include <iostream>
#include "image.hpp"

int main(){
    Image img(400, 200);
    for(int y=0; y<img.height(); y++){
        for(int x=0; x<img.width(); x++){
            double u = static_cast<double>(x) / (img.width()-1);
            double v = static_cast<double>(y) / (img.height()-1);
            Color color = {u, v, 0.25};
            img.set_pixel(x, y, color);
        }
    }
    img.save_ppm("output/gradient.ppm");
    return 0;
}