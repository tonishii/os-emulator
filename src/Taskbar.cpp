#include "Taskbar.h"
#include "imgui.h"
#include <chrono>
#include <ctime>

extern bool IsTaskManagerVisible();
extern void TriggerTaskManager(bool visible);

extern bool IsCalculatorVisible();
extern void TriggerCalculator(bool visible);

extern bool IsAboutOSVisible();
extern void TriggerAboutOS(bool visible);

void Taskbar::draw(GLFWwindow *window)
{
  ImGuiIO &io = ImGui::GetIO();

  float taskbar_height = 60.0f;
  float taskbar_width = 520.0f;
  float button_height = 25.0f;
  float margin = 15.0f;

  float x_pos = (io.DisplaySize.x - taskbar_width) * 0.5f;
  float y_pos = io.DisplaySize.y - taskbar_height - margin;

  // Pin the taskbar (a.k.a. positioning)
  ImGui::SetNextWindowPos(ImVec2(x_pos, y_pos));
  ImGui::SetNextWindowSize(ImVec2(taskbar_width, taskbar_height));

  ImGuiWindowFlags window_flags =
      ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize |
      ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoTitleBar |
      ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoSavedSettings;

  // Styling
  ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 12.0f);
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(15.0f, 0.0f));
  ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 6.0f);

  ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.12f, 0.12f, 0.12f, 0.4f));

  ImGui::Begin("Taskbar", nullptr, window_flags);

  float y_button_center = (taskbar_height - button_height) * 0.5f;
  float y_text_center = (taskbar_height - ImGui::GetTextLineHeight()) * 0.5f;

  // Task Manager Button
  ImGui::SetCursorPosY(y_button_center);

  bool currentState = IsTaskManagerVisible();
  if (ImGui::Button("TskMngr", ImVec2(60.0f, button_height))) {
    TriggerTaskManager(!currentState);
  }

  ImGui::SameLine();
  bool calcState = IsCalculatorVisible();
  if (ImGui::Button("Calc", ImVec2(60.0f, button_height))) {
    TriggerCalculator(!calcState);
  }

  ImGui::SameLine();
  bool abtState = IsAboutOSVisible();
  if (ImGui::Button("About", ImVec2(60.0f, button_height))) {
    TriggerAboutOS(!abtState);
  }

  // Clock Prep
  auto now = std::chrono::system_clock::now();
  auto time = std::chrono::system_clock::to_time_t(now);
  struct tm timeinfo;
#if defined(_WIN32)
  localtime_s(&timeinfo, &time);
#else
  localtime_r(&time, &timeinfo);
#endif

  char clock_buffer[64];
  strftime(clock_buffer, sizeof(clock_buffer), "%I:%M:%S %p", &timeinfo);

  float pwr_btn_width = 60.0f;
  float clock_width = ImGui::CalcTextSize(clock_buffer).x;
  float item_spacing = ImGui::GetStyle().ItemSpacing.x;
  float window_padding = ImGui::GetStyle().WindowPadding.x;

  float right_items_width = clock_width + item_spacing + pwr_btn_width;
  ImGui::SameLine(ImGui::GetWindowWidth() - right_items_width - window_padding);

  // Clock
  ImGui::SetCursorPosY(y_text_center);
  ImGui::TextColored(ImVec4(1.0f, 1.0f, 1.0f, 1.0f), "%s", clock_buffer);

  // Power Button
  ImGui::SameLine();
  ImGui::SetCursorPosY(y_button_center);

  ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
  ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.8f, 0.2f, 0.2f, 1.0f));
  ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.9f, 0.3f, 0.3f, 1.0f));
  ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.6f, 0.1f, 0.1f, 1.0f));

  if (ImGui::Button(" PWR ", ImVec2(pwr_btn_width, button_height))) {
    glfwSetWindowShouldClose(window, GLFW_TRUE);
  }

  ImGui::PopStyleColor(4);

  ImGui::End();

  // Cleanup
  ImGui::PopStyleColor();
  ImGui::PopStyleVar(3);
}
