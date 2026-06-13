#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "booploader.h"
#include <GLFW/glfw3.h>

int main()
{
  // 1. Initialize GLFW & OpenGL Context
  if (!glfwInit())
  {
    return -1;
  }

  // Decide GL+GLSL versions
#if defined(__APPLE__)
  // GL 3.2 + GLSL 150 (Required for macOS)
  const char *glsl_version = "#version 150";
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#else
  // GL 3.0 + GLSL 130 (Good for Windows/Linux)
  const char *glsl_version = "#version 130";
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
#endif

  // Create window with graphics context
  GLFWwindow *window = glfwCreateWindow(1280, 720, "OS Emulator", nullptr, nullptr);
  if (window == nullptr)
  {
    glfwTerminate();
    return -1;
  }
  glfwMakeContextCurrent(window);
  glfwSwapInterval(1); // Enable vsync

  // 2. Setup Dear ImGui context
  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImGuiIO &io = ImGui::GetIO();
  (void)io;

  // Setup Platform/Renderer backends using the window we just created
  ImGui_ImplGlfw_InitForOpenGL(window, true);
  ImGui_ImplOpenGL3_Init(glsl_version);

  BootLoader bl;

  while (!bl.isDone())
  {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    bl.renderBaseConsole();

    // Render
    ImGui::Render();

    // Update viewport size in case window is resized
    int display_w, display_h;
    glfwGetFramebufferSize(window, &display_w, &display_h);
    glViewport(0, 0, display_w, display_h);

    // Clear the screen
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f); // Dark grey background
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw ImGui
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    // Swap buffers
    glfwSwapBuffers(window);
  }

  // 3. Main Emulator Loop
  while (!glfwWindowShouldClose(window))
  {
    glfwPollEvents();

    // Start the ImGui frame
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    // Build your emulator UI
    ImGui::Begin("Emulator Debugger");
    ImGui::Text("CPU Registers");

    // // Add your emulator hooks here
    ImGui::End();

    // Render
    ImGui::Render();

    // Update viewport size in case window is resized
    int display_w, display_h;
    glfwGetFramebufferSize(window, &display_w, &display_h);
    glViewport(0, 0, display_w, display_h);

    // Clear the screen
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f); // Dark grey background
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw ImGui
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    // Swap buffers
    glfwSwapBuffers(window);
  }

  // 4. Cleanup
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();

  // Clean up GLFW
  glfwDestroyWindow(window);
  glfwTerminate();

  return 0;
}
