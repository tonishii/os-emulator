#include "imgui.h"

class TaskManager {
private:
    bool m_IsVisible = false;

public:
    void SetVisible(bool visible) { m_IsVisible = visible; }
    
    void Draw() {
        if (!m_IsVisible) return;

        if (ImGui::Begin("Task Manager", &m_IsVisible)) {
            ImGui::Text("Processes");
            ImGui::BeginTable("table2", 7);
            // above columns
            ImGui::TableSetupColumn("Process Name");
            ImGui::TableSetupColumn("PID");
            ImGui::TableSetupColumn("CPU");
            ImGui::TableSetupColumn("Memory");
            ImGui::TableSetupColumn("Disk");
            ImGui::TableSetupColumn("Network");
            ImGui::TableSetupColumn("GPU");
            ImGui::TableHeadersRow();
            for (int row = 0; row < 4; row++) {
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::Text("Row %d", row);
                ImGui::TableNextColumn();
                ImGui::Text("Some contents");
                ImGui::TableNextColumn();
                ImGui::Text("123.456");
                ImGui::TableNextColumn();
                ImGui::Text("something else");
                ImGui::TableNextColumn();
                ImGui::Text("Some contents");
                ImGui::TableNextColumn();
                ImGui::Text("123.456");
                ImGui::TableNextColumn();
                ImGui::Text("wan");
            }
            ImGui::EndTable();
        }
        ImGui::End();
    }
};

// 2. Create a single global instance of this class inside this file
static TaskManager taskManager;

void TriggerTaskManager(bool visible) {
    taskManager.SetVisible(visible);
}

void DrawTaskManager() {
    taskManager.Draw();
}