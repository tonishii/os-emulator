#include "Desktop.h"
#include "imgui.h"
#include "stb_image.h"
#define _CRT_SECURE_NO_WARNINGS
#define STB_IMAGE_IMPLEMENTATION
#if defined(IMGUI_IMPL_OPENGL_ES2)
#include <GLES2/gl2.h>
#endif
#include <GLFW/glfw3.h>
#include <chrono>
#include <ctime>

// Simple helper function to load an image into a OpenGL texture with common settings
bool LoadTextureFromMemory(const void* data, size_t data_size, GLuint* out_texture, int* out_width, int* out_height)
{
    // Load from file
    int image_width = 0;
    int image_height = 0;
    unsigned char* image_data = stbi_load_from_memory((const unsigned char*)data, (int)data_size, &image_width, &image_height, NULL, 4);
    if (image_data == NULL)
        return false;

    // Create a OpenGL texture identifier
    GLuint image_texture;
    glGenTextures(1, &image_texture);
    glBindTexture(GL_TEXTURE_2D, image_texture);

    // Setup filtering parameters for display
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // Upload pixels into texture
    glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, image_width, image_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image_data);
    stbi_image_free(image_data);

    *out_texture = image_texture;
    *out_width = image_width;
    *out_height = image_height;

    return true;
}

// Open and read a file, then forward to LoadTextureFromMemory()
bool LoadTextureFromFile(const char* file_name, GLuint* out_texture, int* out_width, int* out_height)
{
    FILE* f = fopen(file_name, "rb");
    if (f == NULL)
        return false;
    fseek(f, 0, SEEK_END);
    size_t file_size = (size_t)ftell(f);
    if (file_size == -1)
        return false;
    fseek(f, 0, SEEK_SET);
    void* file_data = IM_ALLOC(file_size);
    fread(file_data, 1, file_size, f);
    fclose(f);
    bool ret = LoadTextureFromMemory(file_data, file_size, out_texture, out_width, out_height);
    IM_FREE(file_data);
    return ret;
}

void Desktop::init() {
    #if defined(_WIN32)
        is_loaded = LoadTextureFromFile("..\\..\\images\\wallpaperflare.com_wallpaper-2.jpg", &bg_texture, &bg_width, &bg_height);
    #else
        is_loaded = LoadTextureFromFile("../images/wallpaperflare.com_wallpaper-2.jpg", &bg_texture, &bg_width, &bg_height);
    #endif
}

void Desktop::draw(GLFWwindow* window){
    ImGui::SetNextWindowPos(ImVec2(0,0));
    ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
    ImGui::Begin("Desktop", nullptr, 
        ImGuiWindowFlags_NoCollapse | 
        ImGuiWindowFlags_NoMove | 
        ImGuiWindowFlags_NoBringToFrontOnFocus |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoTitleBar
    );

    if (is_loaded && bg_texture != 0) {
        ImGui::GetWindowDrawList()->AddImage(
            (ImTextureID)(intptr_t)bg_texture, 
            ImVec2(0, 0), 
            ImGui::GetIO().DisplaySize
        );
    } else {
        ImGui::TextColored(ImVec4(1, 0, 0, 1), "Failed to load background image!");
    }

    clock();

    ImVec2 pwr_btn_pos = ImVec2(ImGui::GetIO().DisplaySize.x - 80.0f, ImGui::GetIO().DisplaySize.y - 45.0f); 
    ImGui::SetCursorScreenPos(pwr_btn_pos);

    // Render the button
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(255.0f, 0.0f, 0.0f, 1.0f));

    if (ImGui::Button(" PWR ", ImVec2(60.0f, 30.0f))) {
        glfwSetWindowShouldClose(window, GLFW_TRUE); 
    }
        
    ImGui::PopStyleColor();

    ImGui::End();
}

void Desktop::clock(){
    auto now = std::chrono::system_clock::now(); 
    auto time = std::chrono::system_clock::to_time_t(now); 
    struct tm timeinfo; 
    #if defined(_WIN32)
        localtime_s(&timeinfo, &time);  
    #else
        localtime_r(&time, &timeinfo);    
    #endif

    char buffer[64]; 
    strftime(buffer, sizeof(buffer), "%I:%M:%S %p", &timeinfo); 

    ImVec2 textSize = ImGui::CalcTextSize(buffer); 
    ImVec2 screen_pos = ImVec2(ImGui::GetIO().DisplaySize.x - textSize.x - 90.0f, ImGui::GetIO().DisplaySize.y - 40.0f); 

    ImGui::SetCursorScreenPos(screen_pos); 

    ImGui::SetWindowFontScale(1.5f);
    ImGui::TextColored(ImVec4(1, 1, 1, 1), "%s", buffer);

}