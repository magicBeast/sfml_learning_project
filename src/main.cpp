#include <SFML/Graphics.hpp>
#include <string>
#include <print>
#include <imgui.h>              // Core ImGui functionality
#include <imgui-SFML.h>         // SFML integration for ImGui

int main()
{
    unsigned width = 1920;
    unsigned height = 1080;
    auto window = sf::RenderWindow(sf::VideoMode({width, height}), "CMake SFML Project");
    window.setFramerateLimit(60);

    // Initialize ImGui-SFML
    // This sets up ImGui to work with the SFML window and loads default fonts
    if (!ImGui::SFML::Init(window))
    {
        return -1;
    }

    sf::CircleShape fat_cat(7.0f);
    fat_cat.setOrigin(fat_cat.getGeometricCenter());
    fat_cat.setPosition({ static_cast<float>(width) / 2.0f, static_cast<float>(height) / 2.0f});

    // FPS tracking
    sf::Font font;
    if (!font.openFromFile("/Users/don/Library/Fonts/MesloLGLNerdFontMono-Regular.ttf"))
    {
        // Fallback to system monospace font location
        [[maybe_unused]] bool loaded = font.openFromFile("/System/Library/Fonts/Monaco.ttf");
    }

    sf::Text fpsText(font);
    fpsText.setCharacterSize(20);
    fpsText.setFillColor(sf::Color::Green);
    fpsText.setPosition({10.0f, 10.0f});

    sf::Clock clock;
    sf::Clock avgClock;
    int frameCount = 0;
    float avgFps = 0.0f;

    // Clock for ImGui delta time
    // ImGui needs to know elapsed time since last frame for animations and input
    sf::Clock deltaClock;

    while (window.isOpen())
    {
        // Calculate FPS
        sf::Time frameTime = clock.restart();
        float fps = 1.0f / frameTime.asSeconds();
        frameCount++;

        // Calculate average every 10 seconds
        if (avgClock.getElapsedTime().asSeconds() >= 10.0f)
        {
            avgFps = static_cast<float>(frameCount) / avgClock.getElapsedTime().asSeconds();
            frameCount = 0;
            avgClock.restart();
        }

        fpsText.setString("FPS: " + std::to_string(static_cast<int>(fps)) +
                         "\nAvg (10s): " + std::to_string(static_cast<int>(avgFps)));

        while (const std::optional event = window.pollEvent())
        {
            // Let ImGui process the event first (for UI interactions)
            // This allows ImGui to capture mouse clicks, keyboard input, etc.
            ImGui::SFML::ProcessEvent(window, *event);

            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }

        // Update ImGui for this frame
        // Pass the delta time so ImGui can handle animations and time-based behavior
        ImGui::SFML::Update(window, deltaClock.restart());

        // Example ImGui window
        // Begin() creates a window, returns false if window is collapsed
        ImGui::Begin("Hello, ImGui!");
        ImGui::Text("This is a demo ImGui window");
        ImGui::Text("FPS: %d", static_cast<int>(fps));
        ImGui::Text("Avg FPS (10s): %d", static_cast<int>(avgFps));
        if (ImGui::Button("Click me!"))
        {
            std::println("Button was clicked!\n");
        }
        ImGui::End();

        //Render
        window.clear();

        //Drawing SFML objects
        window.draw(fat_cat);
        window.draw(fpsText);

        // Render ImGui on top of everything
        // This converts ImGui draw data into SFML draw calls
        ImGui::SFML::Render(window);

        window.display();
    }

    // Clean up ImGui resources before exiting
    // This releases fonts, textures, and other ImGui-SFML resources
    ImGui::SFML::Shutdown();
}
