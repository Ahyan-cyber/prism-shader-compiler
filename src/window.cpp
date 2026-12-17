#include "window.hpp"

#include <GLFW/glfw3.h>
#include <algorithm>
#include <stdexcept>

ShaderWindow::ShaderWindow(int win_width, int win_height, int tex_width, int tex_height, const std::string& title)
    : tex_width_(tex_width), tex_height_(tex_height){
        rgb_buffer_.resize(static_cast<std::size_t>(tex_width_) * tex_height_ * 3, 0);
        if(!glfwInit())
            throw std::runtime_error("Failed to initialize GLFW");
        
        window_ = glfwCreateWindow(win_width, win_height, title.c_str(), nullptr, nullptr);
        if(!window_){
            glfwTerminate();
            throw std::runtime_error("Failed to create GLFW Window");
        }
        glfwMakeContextCurrent(window_);
        glfwSwapInterval(1);

        glEnable(GL_TEXTURE_2D);
        glGenTextures(1, &texture_id_);
        glBindTexture(GL_TEXTURE_2D, texture_id_);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB8, tex_width_, tex_height_, 0, GL_RGB, GL_UNSIGNED_BYTE, nullptr);
    }

ShaderWindow::~ShaderWindow(){
    if(texture_id_ != 0) glDeleteTextures(1, &texture_id_);
    if(window_) glfwDestroyWindow(window_);
    glfwTerminate();
}

void ShaderWindow::set_pixel(int x, int y, double r, double g, double b){
    auto to_byte = [](double c) -> std::uint8_t {
        return static_cast<std::uint8_t>(std::clamp(c, 0.0, 1.0) * 255.0);
    };

    std::size_t idx = (static_cast<std::size_t>(y) * tex_width_ + x) * 3;
    rgb_buffer_[idx + 0] = to_byte(r);
    rgb_buffer_[idx + 1] = to_byte(g);
    rgb_buffer_[idx + 2] = to_byte(b);
}

void ShaderWindow::present(){
    int fb_w, fb_h;
    glfwGetFramebufferSize(window_, &fb_w, &fb_h);
    glViewport(0, 0, fb_w, fb_h);

    glBindTexture(GL_TEXTURE_2D, texture_id_);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, tex_width_, tex_height_, GL_RGB, GL_UNSIGNED_BYTE, rgb_buffer_.data());

    glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 1.0f); glVertex2f(-1.0f, -1.0f);
        glTexCoord2f(1.0f, 1.0f); glVertex2f( 1.0f, -1.0f);
        glTexCoord2f(1.0f, 0.0f); glVertex2f( 1.0f,  1.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex2f(-1.0f,  1.0f);
    glEnd();

    glfwSwapBuffers(window_);
    glfwPollEvents();
}

bool ShaderWindow::should_close() const {
    return  (glfwWindowShouldClose(window_) != 0) || (glfwGetKey(window_, GLFW_KEY_ESCAPE) == GLFW_PRESS);
}

double ShaderWindow::elapsed_time() const {
    return glfwGetTime();
}

void ShaderWindow::set_title(const std::string& title){
    glfwSetWindowTitle(window_, title.c_str());
}

WindowAction ShaderWindow::poll_action() const {
    struct KeyMapping{
        int glfw_key;
        WindowAction action;
    };

    static const KeyMapping mappings[] = {
        { GLFW_KEY_1,     WindowAction::Preset1 },
        { GLFW_KEY_2,     WindowAction::Preset2 },
        { GLFW_KEY_3,     WindowAction::Preset3 },
        { GLFW_KEY_4,     WindowAction::Preset4 },
        { GLFW_KEY_SPACE, WindowAction::TogglePause },
        { GLFW_KEY_R,     WindowAction::ResetTime },
        { GLFW_KEY_H,     WindowAction::HotReload }
    };
    
    static bool was_pressed[7] = { false };

    WindowAction triggered = WindowAction::None;
    for(int i=0; i<7; i++){
        bool is_pressed = (glfwGetKey(window_, mappings[i].glfw_key) == GLFW_PRESS);
        if(is_pressed && !was_pressed[i] && triggered == WindowAction::None)
            triggered = mappings[i].action;
        was_pressed[i] = is_pressed;
    }
    return triggered;
}