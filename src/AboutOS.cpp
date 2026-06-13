#include "imgui.h"
#include <string>

class AboutOS {
  private:
    bool m_IsVisible = false;
    int m_SelectedTab = 0;

  public:
    void SetVisible(bool visible) { m_IsVisible = visible; }
    bool IsVisible() const { return m_IsVisible; }

    void Draw() {
      if (!m_IsVisible)
        return;

      ImGui::SetNextWindowSize(ImVec2(520, 340), ImGuiCond_FirstUseEver);

      if (ImGui::Begin("About My OS", &m_IsVisible, ImGuiWindowFlags_NoCollapse)) {

        if (ImGui::BeginTable("AboutLayout", 2, ImGuiTableFlags_Resizable)) {
          ImGui::TableSetupColumn("Sidebar", ImGuiTableColumnFlags_WidthFixed, 130.0f);
          ImGui::TableSetupColumn("Content", ImGuiTableColumnFlags_WidthStretch);
          ImGui::TableNextRow();

          ImGui::TableNextColumn();

          if (ImGui::Selectable("System Overview", m_SelectedTab == 0))
            m_SelectedTab = 0;
          ImGui::Spacing();
          if (ImGui::Selectable("Hardware Specs", m_SelectedTab == 1))
            m_SelectedTab = 1;
          ImGui::Spacing();
          if (ImGui::Selectable("Contributors", m_SelectedTab == 2))
            m_SelectedTab = 2;

          ImGui::TableNextColumn();
          ImGui::Separator();

          if (m_SelectedTab == 0) {
            // Tab 0: Overview
            if (m_SelectedTab == 0) {
              ImGui::TextColored(ImVec4(0.3f, 0.6f, 0.9f, 1.0f), "CSOPESY Emulator OS");
              ImGui::Text("Version: 1.0.4 (Stable Build)");
              ImGui::Text("Environment: Dear ImGui Desktop Interface");
              ImGui::Spacing();
              ImGui::Separator();
              ImGui::Spacing();
              ImGui::TextWrapped("This emulator simulates standard operating system behaviors, scheduling metrics, and lightweight native utility software assemblies.");
            }

            ImGui::TextColored(ImVec4(0.3f, 0.6f, 0.9f, 1.0f), "CSOPESY Emulator OS");
            ImGui::Text("Version: 1.0.4 (Stable Build)");
            ImGui::Text("Environment: Dear ImGui Desktop Interface");
            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();
            ImGui::TextWrapped("This emulator simulates standard operating system behaviors, scheduling metrics, and lightweight native utility software assemblies.");
          } else if (m_SelectedTab == 1) {
            // Tab 1: Specs
            ImGui::TextColored(ImVec4(0.3f, 0.6f, 0.9f, 1.0f), "Virtual Architecture Specs");
            ImGui::Separator();
            ImGui::Spacing();

            if (ImGui::BeginTable("SpecsGrid", 2))
            {
              ImGui::TableNextRow();
              ImGui::TableNextColumn();
              ImGui::Text("Host CPU:");
              ImGui::TableNextColumn();
              ImGui::Text("Apple Silicon ARM64 / x86_64 Virtualized");

              ImGui::TableNextRow();
              ImGui::TableNextColumn();
              ImGui::Text("Allocated RAM:");
              ImGui::TableNextColumn();
              ImGui::Text("4.00 GB (Simulated Heap)");

              ImGui::TableNextRow();
              ImGui::TableNextColumn();
              ImGui::Text("Graphics Engine:");
              ImGui::TableNextColumn();
              ImGui::Text("OpenGL 3.2 Core Profile (GLFW)");

              ImGui::TableNextRow();
              ImGui::TableNextColumn();
              ImGui::Text("Display Scale:");
              ImGui::TableNextColumn();
              ImGui::Text("%.2fx DPI Scale Factor", ImGui::GetIO().DisplayFramebufferScale.x);

              ImGui::EndTable();
            }
          }
          else if (m_SelectedTab == 2)
          {
            // Tab 2: Contributors
            ImGui::TextColored(ImVec4(0.3f, 0.6f, 0.9f, 1.0f), "Development Team");
            ImGui::Separator();
            ImGui::Spacing();

            ImGui::Text("* Anthony Libut");
            ImGui::Spacing();

            ImGui::Text("* Jericho Reyes");
            ImGui::Spacing();

            ImGui::Text("* John");
            ImGui::Spacing();

            ImGui::Text("* Ross Tan");
          }

          ImGui::EndTable();
        }
      }
      ImGui::End();
    }
};

static AboutOS aboutOS;

bool IsAboutOSVisible() { return aboutOS.IsVisible(); }
void TriggerAboutOS(bool visible) { aboutOS.SetVisible(visible); }
void DrawAboutOS() { aboutOS.Draw(); }
