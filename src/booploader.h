#pragma once
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <GLFW/glfw3.h>
#include <chrono>

class BootLoader
{
    std::chrono::time_point<std::chrono::steady_clock> epoch;

public:
    BootLoader();

    bool isDone();
    double getElapsed();

    void renderBaseConsole();
    void renderBootLoadingStage();
};
