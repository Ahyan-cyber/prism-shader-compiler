#pragma once

#include <cstdint>
#include <string>
#include <vector>

struct GLFWwindow;

enum class WindowAction {
    None,
    Preset1,
    Preset2,
    Preset3,
    Preset4,
    TogglePause,
    ResetTime,
    HotReload
};

class ShaderWindow{
private:
    int tex_width_;
    int tex_height_;
    GLFWwindow* window_ = nullptr;
    unsigned int texture_id_ = 0;
    std::vector<std::uint8_t> rgb_buffer_;

public:
    ShaderWindow(int win_width, int win_height, int tex_width, int tex_height, const std::string& title);
    ~ShaderWindow();

    ShaderWindow(const ShaderWindow&) = delete;
    ShaderWindow& operator=(const ShaderWindow&) = delete;

    void set_pixel(int x, int y, double r, double g, double b);
    void present();

    bool should_close() const;
    double elapsed_time() const;
    void set_title(const std::string& title);

    WindowAction poll_action() const;
};