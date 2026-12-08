#include "image.hpp"
#include <fstream>
#include <algorithm>

Image::Image(int width, int height)
    : width_(std::max(0, width)), height_(std::max(0, height)), pixels_(width_*height_) {}

int Image::width() const {
    return width_;
}

int Image::height() const {
    return height_;
}

void Image::set_pixel(int x, int y, const Color& color){
    if (x < 0 || x >= width_ || y < 0 || y >= height_)
        return;
    pixels_[y*width_ + x] = color;
}

Color Image::get_pixel(int x, int y) const{
    if (x < 0 || x >= width_ || y < 0 || y >= height_)
        return Color{};
    return pixels_[y*width_ + x];
}

bool Image::save_ppm(const std::string& filepath) const{
    std::ofstream out(filepath);
    if(!out.is_open()) return false;
    out << "P3\n" << width_ << " " << height_ << "\n255\n";

    for(const auto& pixel : pixels_){
        int r = static_cast<int>(std::clamp(pixel.r, 0.0, 1.0) * 255.0);
        int g = static_cast<int>(std::clamp(pixel.g, 0.0, 1.0) * 255.0);
        int b = static_cast<int>(std::clamp(pixel.b, 0.0, 1.0) * 255.0);
        out << r << " " << g << " " << b << "\n";
    }
    return true;
}