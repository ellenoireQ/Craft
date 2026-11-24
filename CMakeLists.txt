cmake_minimum_required(VERSION 3.14)
project(craft C CXX)

include(FetchContent)

# GLFW
FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw
    GIT_TAG 3.4
)
set(GLFW_BUILD_DOCS OFF CACHE INTERNAL "")
set(GLFW_BUILD_TESTS OFF CACHE INTERNAL "")
set(GLFW_BUILD_EXAMPLES OFF CACHE INTERNAL "")
FetchContent_MakeAvailable(glfw)

set(IMGUI_DIR "${PROJECT_SOURCE_DIR}/vendor/imgui")

add_executable(craftz
    src/main.cpp
    src/glad.c
    src/includes/load_glsl.cpp
    src/includes/Craft/Craft.cpp
    src/includes/Craft/Shader.cpp
    src/includes/Craft/Shapes/Triangle.cpp
    src/includes/Craft/Gui.cpp
    src/includes/Craft/GUI/CraftPanel.cpp

    # ImGui core
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/imgui_demo.cpp

    # ImGui backends (GLFW + OpenGL3)
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)

target_include_directories(craftz PRIVATE
    "${PROJECT_SOURCE_DIR}/src/includes"
    "${IMGUI_DIR}"
    "${IMGUI_DIR}/backends"
)

target_link_libraries(craftz PRIVATE glfw)
