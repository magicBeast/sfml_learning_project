#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>
#include <imgui.h>              // Core ImGui functionality
#include <imgui-SFML.h>         // SFML integration for ImGui

// Current Position Lecture 02 @ 49 minutes in
// ru='cmake --build cmake-build-debug && ./cmake-build-debug/bin/main'

int main()
{
    unsigned window_width = 1920;
    unsigned window_height = 1080;
    auto window = sf::RenderWindow(sf::VideoMode({window_width, window_height}), "CMake SFML Project");
    window.setFramerateLimit(60);

    // Initialize ImGui-SFML
    // This sets up ImGui to work with the SFML window and loads default fonts
    if (!ImGui::SFML::Init(window))
    {
        return -1;
    }

    sf::CircleShape fat_cat(7.0f);
    fat_cat.setOrigin(fat_cat.getGeometricCenter());
    fat_cat.setPosition({static_cast<float>(window_width) / 2.0f, static_cast<float>(window_height) / 2.0f});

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

    ImGui::GetStyle().ScaleAllSizes(2.0f); // Scale all sizes by 2 (for retina displays)
    ImGui::GetIO().FontGlobalScale = 2.0f; // Scale all fonts by 2 (for retina displays)

    // the imgui colour {r, g, b} wheel requires floats from 0-1
    // sfml requires uint8_t from 0-255
    // this is the only really annoying conversion between sfml and imgui
    float c[3] = {0.0f, 1.0f, 1.0f};

    // let's make a shape that we will draw to the screen
    float circle_radius = 50.0f;
    int32_t circle_segments = 32;
    float circle_speed_x = 1.0f;
    float circle_speed_y = 1.0f;
    bool draw_circle = true;
    bool draw_text = true;
    int button_clicks = 0;

    // create the sfml circle shape based on our parameters
    sf::CircleShape circle(circle_radius, circle_segments);
    circle.setPosition({10.0f, 10.0f});

    // let's load a font so we can display some text
    sf::Font myFont;

    // attempt to load the font from a file
    if (!myFont.openFromFile("fonts/Techno.ttf"))
    {
        // if we can't load the font, print an error to the console and exit
        std::cerr << "Failed to load font!\n";
        return -1;
    }
// set up the test object that will be drawn to the screen
    sf::Text text(myFont, "m@gicBe@st was here!", 24);

    // position the top-left corner of the text so that the text aligns on the bottom
    // text character size is in pixels, so move the text up from the bottom by its height
    text.setPosition({0, window_height - static_cast<float>(text.getCharacterSize()) });

    char display_string[255] = "Sample Text";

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
            // Pass the delta time so ImGui can handle animations and time-based behaviour
            ImGui::SFML::Update(window, deltaClock.restart());

            // Example ImGui window
            // Begin() creates a window, returns false if the window is collapsed
            ImGui::Begin("Hello, ImGui!");
            ImGui::Text("I'm not a DND Toolset :-P, maybe one day");
            ImGui::Text("FPS: %d", static_cast<int>(fps));
            ImGui::Text("Avg FPS (10s): %d", static_cast<int>(avgFps));
            ImGui::Text("Button clicked: %d times", button_clicks);
            if (ImGui::Button("Click me!"))
            {
                button_clicks++;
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
