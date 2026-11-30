#include <SFML/Graphics.hpp>
#include "game_parameters.hpp"
#include "game_system.hpp"

int main() {

    // Create the game window
    sf::RenderWindow window(
        sf::VideoMode(
            Parameters::game_width,
            Parameters::game_height
        ),
        "Space Invaders"
    );

    // Limit the framerate
    window.setFramerateLimit(Parameters::frame_rate);

    // Initialise game system
    if (!GameSystem::init()) {
        return 1;
    }

    sf::Clock clock;

    // Main game loop
    while (window.isOpen()) {

        // Calculate delta time
        const float dt = clock.restart().asSeconds();

        // Process events
        sf::Event event;

        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
        }

        // Close game using Escape
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) {
            window.close();
        }

        if (!window.isOpen()) {
            break;
        }

        // Update game system
        GameSystem::update(dt);

        // Render game
        window.clear();

        GameSystem::render(window);

        window.display();
    }

    // Clean up game resources
    GameSystem::clean();

    return 0;
}