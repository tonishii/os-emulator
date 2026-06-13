#include "imgui.h"
#include <vector>
#include <string>

struct Process {
    std::string name;
    int pid;
    float cpu;
    float memory;
    float disk;
    float network;
    float gpu;
};

class TaskManager {
private:
    bool m_IsVisible = false;
    float updTimer = 0.0f;
    float interval = 1.0f;
    std::vector<Process> processes;
    float cpuUtil;
    float memUtil;

public:
    TaskManager() {
        processes = {
            {"VSCode.exe", 170, 21.1f, 0.1f, 0.0f, 0.0f, 0.0f},
            {"Discord.exe", 124, 10.1f, 6.2f, 0.0f, 0.0f, 0.0f},
            {"chromium.exe", 432, 7.15f, 1.1f, 0.0f, 0.0f, 0.0f},
            {"System", 1, 3.1f, 4.8f, 0.1f, 0.0f, 0.1f},
            {"steam.exe", 704, 1.05f, 2.4f, 0.0f, 0.0f, 0.0f}
        };
        cpuUtil = 0.5;
        memUtil = 0.4;
    }
    void SetVisible(bool visible) { m_IsVisible = visible; }
    bool IsVisible() const { return m_IsVisible; }
    void Draw() {
        if (!m_IsVisible) return;

        updTimer += ImGui::GetIO().DeltaTime;
            if (updTimer >= interval) {
                updTimer = 0.0f;

                for (Process& process : processes) {
                    process.cpu = (rand() % 120) / 10.0f;        
                    process.memory += ((rand() % 20) - 10) / 10.0f; 
                    process.memory = std::max(1.0f, process.memory);
                    process.disk = (rand() % 20) / 10.0f;
                    process.network= (float)(rand() % 5);
                    process.gpu = (float)(rand() % 500) / 10;
                }
                cpuUtil = (float)(rand() % 101) / 100.0f;
                memUtil = (float)(rand() % 101) / 100.0f;
            }

        if (ImGui::Begin("Task Manager", &m_IsVisible)) {
            ImGui::Text("Processes");
            ImGui::BeginTable("table2", 7);
            // header columns
            ImGui::TableSetupColumn("Process Name");
            ImGui::TableSetupColumn("PID");
            ImGui::TableSetupColumn("CPU");
            ImGui::TableSetupColumn("Memory");
            ImGui::TableSetupColumn("Disk");
            ImGui::TableSetupColumn("Network");
            ImGui::TableSetupColumn("GPU");
            ImGui::TableHeadersRow();
            // indiv row
            for (const Process& process : processes) {
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::Text("%s", process.name.c_str());
                ImGui::TableNextColumn();
                ImGui::Text("%d", process.pid);
                ImGui::TableNextColumn();
                ImGui::Text("%.1f%%", process.cpu);
                ImGui::TableNextColumn();
                ImGui::Text("%.1f%%", process.memory);
                ImGui::TableNextColumn();
                ImGui::Text("%.1f MB/s", process.disk);
                ImGui::TableNextColumn();
                ImGui::Text("%.1f Mbps", process.network);
                ImGui::TableNextColumn();
                ImGui::Text("%.1f%%", process.gpu);
            }
            ImGui::EndTable();
            ImGui::Text("CPU Utilization");
            ImGui::ProgressBar(cpuUtil, ImVec2(-1.0f, 0.0f));
            ImGui::Text("Memory Utilization");
            ImGui::ProgressBar(memUtil, ImVec2(-1.0f, 0.0f));
        }
        ImGui::End();
    }
};

static TaskManager taskManager;

bool IsTaskManagerVisible() {
    return taskManager.IsVisible(); 
}

void TriggerTaskManager(bool visible) {
    taskManager.SetVisible(visible);
}

void DrawTaskManager() {
    taskManager.Draw();
}