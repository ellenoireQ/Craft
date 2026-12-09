cmake_minimum_required(VERSION 3.14)
project(craft C CXX)

include(FetchContent)

# GLFW
FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw
    GIT_TAG 3.4
)
find_package(Freetype)

option(CRAFT_ENABLE_LOGGING "Enable CRAFT_LOG output" ON)

set(GLFW_BUILD_DOCS OFF CACHE INTERNAL "")
set(GLFW_BUILD_TESTS OFF CACHE INTERNAL "")
set(GLFW_BUILD_EXAMPLES OFF CACHE INTERNAL "")
FetchContent_MakeAvailable(glfw)

set(IMGUI_DIR "${PROJECT_SOURCE_DIR}/vendor/imgui")

add_executable(craft
    src/main.cpp
    src/glad.c

    # ImGui core
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp

    # ImGui backends (GLFW + OpenGL3)
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)

target_include_directories(craft PRIVATE
    "${PROJECT_SOURCE_DIR}/src/includes"
    "${IMGUI_DIR}"
    "${IMGUI_DIR}/backends"
)

target_link_libraries(craft PRIVATE glfw Freetype::Freetype)

if(CRAFT_ENABLE_LOGGING)
    target_compile_definitions(craft PRIVATE CRAFT_ENABLE_LOGGING)
endif()
