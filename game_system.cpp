#include "game_system.hpp"
#include "game_parameters.hpp"
#include <iostream>

// Define static members
sf::Texture GameSystem::spritesheet;
std::vector<std::shared_ptr<Ship>> GameSystem::ships;

bool GameSystem::init() {

    // Load the sprite sheet
    if (!spritesheet.loadFromFile("res/img/invaders_sheet.png")) {
        std::cerr << "Failed to load spritesheet!" << std::endl;
        return false;
    }

    const int size = Parameters::sprite_size;

    // First invader
    std::shared_ptr<Invader> inv1 = std::make_shared<Invader>(
        sf::IntRect(0, 0, size, size),
        sf::Vector2f(100.f, 100.f)
    );

    // Second invader
    std::shared_ptr<Invader> inv2 = std::make_shared<Invader>(
        sf::IntRect(size * 2, 0, size, size),
        sf::Vector2f(200.f, 100.f)
    );

    // Third invader
    std::shared_ptr<Invader> inv3 = std::make_shared<Invader>(
        sf::IntRect(size * 4, 0, size, size),
        sf::Vector2f(300.f, 100.f)
    );

    // Add all invaders to the vector
    ships.push_back(inv1);
    ships.push_back(inv2);
    ships.push_back(inv3);

    return true;
}

void GameSystem::update(const float& dt) {

    // Update every ship
    for (std::shared_ptr<Ship>& s : ships) {
        s->update(dt);
    }
}

void GameSystem::render(sf::RenderWindow& window) {

    // Render every ship
    for (const std::shared_ptr<Ship>& s : ships) {
        window.draw(*(s.get()));
    }
}

void GameSystem::clean() {

    // Release the ships
    ships.clear();
}