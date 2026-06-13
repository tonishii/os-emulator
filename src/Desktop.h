#pragma once
#if defined(IMGUI_IMPL_OPENGL_ES2)
#include <GLES2/gl2.h>
#endif
#include <GLFW/glfw3.h>

class Desktop {
private:
    GLuint bg_texture = 0;
    int bg_width = 0;
    int bg_height = 0;
    bool is_loaded = false;

public:
    void init(); 
    void draw(GLFWwindow* window);
    void clock();
};