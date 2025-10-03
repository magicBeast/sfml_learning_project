cmake_minimum_required(VERSION 4.0.2)
project(sfml_learning_project LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include(FetchContent)

# Fetch SFML 3.0.2 from GitHub
# EXCLUDE_FROM_ALL prevents SFML examples/tests from being built
# SYSTEM marks SFML headers as system headers to suppress warnings
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.2
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

# Fetch Dear ImGui library
# This is the core ImGui library that provides the UI framework
FetchContent_Declare(imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.91.7
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
)
FetchContent_MakeAvailable(imgui)

# Fetch ImGui-SFML binding library
# This library bridges ImGui with SFML, handling event processing and rendering
# IMGUI_DIR tells ImGui-SFML where to find the ImGui source files
# IMGUI_SFML_FIND_SFML=OFF prevents ImGui-SFML from calling find_package(SFML)
# since we're using FetchContent and SFML targets are already available
FetchContent_Declare(imgui-sfml
    GIT_REPOSITORY https://github.com/SFML/imgui-sfml.git
    GIT_TAG master
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
)
set(IMGUI_DIR ${imgui_SOURCE_DIR})
set(IMGUI_SFML_FIND_SFML OFF)
FetchContent_MakeAvailable(imgui-sfml)

add_executable(main src/main.cpp)
target_compile_features(main PRIVATE cxx_std_23)

# Link SFML Graphics (includes Window and System) and ImGui-SFML
# ImGui-SFML::ImGui-SFML automatically brings in the ImGui dependency
target_link_libraries(main PRIVATE SFML::Graphics ImGui-SFML::ImGui-SFML)

# Copy fonts directory to build output so fonts can be loaded at runtime
file(COPY ${CMAKE_SOURCE_DIR}/fonts DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})
