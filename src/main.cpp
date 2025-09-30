#include <SFML/Graphics.hpp>
#include <string>

int main()
{
    unsigned width = 1920;
    unsigned height = 1080;
    auto window = sf::RenderWindow(sf::VideoMode({width, height}), "CMake SFML Project");
    window.setFramerateLimit(60);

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
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }
        //Render
        window.clear();

        //Drawing
        window.draw(fat_cat);
        window.draw(fpsText);

        window.display();
    }
}
