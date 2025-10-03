# ImGui Integration with SFML 3 - Notes

## What We Did

### 1. Added ImGui and ImGui-SFML Dependencies (CMakeLists.txt)

```cmake
# Fetch Dear ImGui v1.91.7
FetchContent_Declare(imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.91.7
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
)
FetchContent_MakeAvailable(imgui)

# Fetch ImGui-SFML binding (SFML 3 support in master branch)
FetchContent_Declare(imgui-sfml
    GIT_REPOSITORY https://github.com/SFML/imgui-sfml.git
    GIT_TAG master
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
)
set(IMGUI_DIR ${imgui_SOURCE_DIR})
set(IMGUI_SFML_FIND_SFML OFF)  # We're using FetchContent, not find_package
FetchContent_MakeAvailable(imgui-sfml)

# Link to executable
target_link_libraries(main PRIVATE SFML::Graphics ImGui-SFML::ImGui-SFML)
```

### 2. Updated main.cpp with ImGui Integration

**Include headers:**
```cpp
#include <imgui.h>              // Core ImGui functionality
#include <imgui-SFML.h>         // SFML integration
```

**Initialize ImGui after window creation:**
```cpp
if (!ImGui::SFML::Init(window))
{
    return -1;
}
```

**Add delta clock for ImGui timing:**
```cpp
sf::Clock deltaClock;
```

**Process ImGui events in event loop:**
```cpp
ImGui::SFML::ProcessEvent(window, *event);
```

**Update ImGui each frame:**
```cpp
ImGui::SFML::Update(window, deltaClock.restart());
```

**Create ImGui UI (example window):**
```cpp
ImGui::Begin("Hello, ImGui!");
ImGui::Text("This is a demo ImGui window");
ImGui::Text("FPS: %d", static_cast<int>(fps));
if (ImGui::Button("Click me!"))
{
    std::println("Button was clicked!\n");
}
ImGui::End();
```

**Render ImGui (after SFML drawing, before display):**
```cpp
window.draw(fat_cat);        // SFML objects
window.draw(fpsText);
ImGui::SFML::Render(window); // ImGui on top
window.display();
```

**Cleanup before exit:**
```cpp
ImGui::SFML::Shutdown();
```

### 3. Key Configuration Details

- **CMake Version:** 4.0.2 (CLion bundled version)
- **C++ Standard:** C++23 (for `std::println` support)
- **SFML Version:** 3.0.2 (uses OpenGL, not Metal on macOS)
- **ImGui Version:** 1.91.7
- **ImGui-SFML:** Master branch (official SFML 3 support)

### 4. Important Notes

**SFML 3 + ImGui-SFML on macOS:**
- Uses OpenGL (Apple's deprecated 4.1)
- "Failed to set render target inactive" warnings on shutdown are **harmless**
- This is a known SFML 3 + macOS cleanup issue

**ImGui-SFML Backend:**
- ImGui-SFML now officially supports SFML 3 (master branch as of 2025)
- Uses OpenGL backend only (no Metal support yet)
- `IMGUI_SFML_FIND_SFML=OFF` required when using FetchContent

### 5. Git / CLion Issues Encountered

**CLion's Git Commit Panel is BROKEN:**
- Shows phantom files from `cmake-build-debug/_deps/`
- Can commit wrong file versions
- **Solution:** Always use terminal or `lazygit` for Git operations

**gitignore additions:**
```gitignore
# Build directories
cmake-build-*/

# macOS
.DS_Store
._*

# ImGui settings
imgui.ini
```

### 6. Build Commands

```bash
# Configure and build
cmake -B cmake-build-debug
cmake --build cmake-build-debug

# Run
./cmake-build-debug/bin/main
```

### 7. Future Considerations

- **For Metal rendering:** Would need SDL3 (has Metal backend) or wait for SFML Metal support
- **For production:** Consider pinning ImGui-SFML to a specific tag instead of master
- **OpenGL deprecation:** Works fine for now, but Apple may remove OpenGL in future macOS versions

## Resources

- [ImGui-SFML GitHub](https://github.com/SFML/imgui-sfml)
- [SFML 3 Documentation](https://www.sfml-dev.org/)
- [Dear ImGui](https://github.com/ocornut/imgui)
