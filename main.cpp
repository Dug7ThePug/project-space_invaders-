#include <SFML/Graphics.hpp>
#include <iostream>

// Game parameters
const int gameWidth = 800;
const int gameHeight = 600;

// Game objects
sf::Texture spritesheet;
sf::Sprite invader;

bool init() {

    // Load sprite sheet
    if (!spritesheet.loadFromFile("res/img/invaders_sheet.png")) {
        std::cerr << "Failed to load spritesheet!" << std::endl;
        return false;
    }

    // Assign texture to invader
    invader.setTexture(spritesheet);

    // Select the first sprite
    invader.setTextureRect(
        sf::IntRect(sf::Vector2i(0, 0), sf::Vector2i(32, 32))
    );

    return true;
}

void update(float dt) {
    // Game logic will go here
}

void render(sf::RenderWindow& window) {
    // Draw the invader
    window.draw(invader);
}

void clean() {
    // Free up memory if necessary
}

int main() {

    // Create the window
    sf::RenderWindow window(
        sf::VideoMode(gameWidth, gameHeight), "Space Invaders"
    );

    window.setFramerateLimit(60);

    // Initialise the game
    if (!init())
        return 1;

    sf::Clock clock;

    while (window.isOpen()) {

        // Calculate delta time
        const float dt = clock.restart().asSeconds();

        // Handle events
        sf::Event event;

        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // Close game using Escape
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
            window.close();

        if (!window.isOpen())
            break;

        // Update game logic
        update(dt);

        // Render game
        window.clear();
        render(window);
        window.display();
    }

    clean();

    return 0;
}