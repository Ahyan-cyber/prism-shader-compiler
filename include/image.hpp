#pragma once
#include <vector>
#include <string>

struct Color
{
    double r = 0.0;
    double g = 0.0;
    double b = 0.0;
};

class Image
{
private:
    int width_, height_;
    std::vector<Color> pixels_;
public:
    Image(int width, int height);

    int width() const;
    int height() const;

    void set_pixel(int x, int y, const Color& color);
    Color get_pixel(int x, int y) const;

    bool save_ppm(const std::string& filepath) const;
};