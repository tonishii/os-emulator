#include "imgui.h"

class TaskManager {
private:
    bool m_IsVisible = false;

public:
    void SetVisible(bool visible) { m_IsVisible = visible; }
    
    void Draw() {
        if (!m_IsVisible) return;

        if (ImGui::Begin("Task Manager", &m_IsVisible)) {
            ImGui::Text("why does yuri on ice have yuri in its name if its yaoi");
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