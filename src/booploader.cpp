#include "booploader.h"

BootLoader::BootLoader()
{
    epoch = std::chrono::steady_clock().now();
}

void BootLoader::renderBaseConsole()
{
    // Build your emulator UI
    const ImGuiViewport *viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);

    // 2. Set the window style overrides to eliminate padding and borders
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8.0f, 8.0f)); // Adjust internal padding to taste

    // 3. Apply strict window flags to disable all interactive resizing, moving, and title bars
    ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;

    // 4. Begin the window using our forced size and flags
    // (Notice we pass nullptr instead of p_open because a persistent fullscreen app doesn't have a close 'X' button)
    if (!ImGui::Begin("ytt", nullptr, window_flags))
    {
        ImGui::End();
        ImGui::PopStyleVar(3); // Don't forget to pop style variables even if it fails
        return;
    }

    // std::ostringstream out;
    // auto t1 = std::chrono::steady_clock().now();
    // auto t0 = epoch;
    // out << (std::chrono::duration<double>(t1 - t0).count());
    // ImGui::Text(out.str().c_str());
    renderBootLoadingStage();

    // 5. End the window and pop the style variables at the very bottom
    ImGui::PopStyleVar(3); // Restore original style states
    ImGui::End();
}

double BootLoader::getElapsed()
{

    auto t1 = std::chrono::steady_clock().now();
    auto t0 = epoch;
    double elapsed = std::chrono::duration<double>(t1 - t0).count();
    return elapsed;
}

bool BootLoader::isDone()
{
    return getElapsed() >= 6.0;
}

void BootLoader::renderBootLoadingStage()
{
    double elapsed = getElapsed();
    ImGui::Text(std::to_string(elapsed).c_str());

    double stage1Wall = 0.1;
    double stage2Wall = 1.6;
    double stage3Wall = 5.1;

    // Stage 0: render nothing

    if (elapsed < stage1Wall)
        return;

    // Stage 1: Group info and such
    ImGui::Text("Group IV");
    ImGui::Text("Submitted on: 2026-06-13");
    ImGui::Text("Members: Balajadia, Libut, Reyes, Tan");

    if (elapsed < stage2Wall)
        return;

    // Stage 2: Memory Test
    int maxMemory = 64000;
    double portionChecked = 1 - std::max(0.0, (stage3Wall - elapsed) / (stage3Wall - stage2Wall));
    int memoryCount = (int)(maxMemory * portionChecked); // simplify this
    std::string outputRamChecked = "Checking RAM : " + std::to_string(memoryCount) + (memoryCount == maxMemory ? " OK" : "");

    ImGui::Text("\n\n");
    ImGui::Text("Memory Test");
    ImGui::Text(outputRamChecked.c_str());

    if (elapsed < stage3Wall)
        return;

    // Stage
    ImGui::Text("\n\n");
    ImGui::Text("CPU Type: Yung Mabilis");
    ImGui::Text("BIOS Version: This one");
    ImGui::Text("Main Processor: Yung Mabilis");
    ImGui::Text("Numberic Processor: Built-in");
    ImGui::Text("");
    ImGui::Text("Primary Master:\t4206967 MB WDCAC2420H");
    ImGui::Text("Primary Slave:\tNone");
    ImGui::Text("Secondary Master:\tCD-ROM LTN-305A");
    ImGui::Text("Secondary Slave:\tNone");
}