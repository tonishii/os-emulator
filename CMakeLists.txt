cmake_minimum_required(VERSION 3.10)
project(OsEmulator)

set(CMAKE_CXX_STANDARD 17)

if (APPLE)
    find_package(glfw3 REQUIRED)
endif()
find_package(OpenGL REQUIRED)

set(SOURCES
    src/main.cpp
    src/TaskManager.cpp
    src/Taskbar.cpp
    src/Desktop.cpp
    src/Calculator.cpp
    src/AboutOS.cpp
    src/booploader.cpp
    src/booploader.h
    # src/emulator.cpp

    # --- THE CORE IMGUI FILES ---
    vendor/imgui/imgui.cpp
    vendor/imgui/imgui_demo.cpp
    vendor/imgui/imgui_draw.cpp
    vendor/imgui/imgui_tables.cpp
    vendor/imgui/imgui_widgets.cpp

    # --- THE BACKEND IMGUI FILES ---
    vendor/imgui/backends/imgui_impl_glfw.cpp
    vendor/imgui/backends/imgui_impl_opengl3.cpp

    # --- STB IMAGE ---
    vendor/stb_image/stb_image.cpp
)

add_executable(OsEmulator ${SOURCES})

target_include_directories(OsEmulator PRIVATE
    vendor/imgui
    vendor/imgui/backends
    vendor/stb_image
)

target_link_libraries(OsEmulator PRIVATE OpenGL::GL)

# macOS specific linking for Apple Frameworks
if (APPLE)
  target_link_libraries(OsEmulator PRIVATE glfw)
  target_link_libraries(OsEmulator PRIVATE "-framework Cocoa" "-framework IOKit" "-framework CoreVideo")
else()
  target_include_directories(OsEmulator PRIVATE "C:/glfw-3.4.bin.WIN64/include")
  target_link_libraries(OsEmulator PRIVATE "C:/glfw-3.4.bin.WIN64/lib-vc2022/glfw3.lib")
endif()
