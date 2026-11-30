#include "game_system.hpp"
#include "game_parameters.hpp"
#include <iostream>

// Define static members
sf::Texture GameSystem::spritesheet;

std::vector<std::shared_ptr<Ship>> GameSystem::ships;

sf::Sprite GameSystem::_invader;

bool GameSystem::init() {

    // Load the sprite sheet
    if (!spritesheet.loadFromFile("res/img/invaders_sheet.png")) {
        std::cerr << "Failed to load spritesheet!" << std::endl;
        return false;
    }

    // Assign the texture to the temporary invader
    _invader.setTexture(spritesheet);

    // Select the first sprite
    _invader.setTextureRect(
        sf::IntRect(
            0,
            0,
            Parameters::sprite_size,
            Parameters::sprite_size
        )
    );

    return true;
}

void GameSystem::update(const float& dt) {

    // Update all ships
    for (const auto& ship : ships) {
        ship->update(dt);
    }
}

void GameSystem::render(sf::RenderWindow& window) {

    // Draw the temporary invader
    window.draw(_invader);

    // Draw all ships
    for (const auto& ship : ships) {
        window.draw(*ship);
    }
}

void GameSystem::clean() {

    // Release the vector's ownership of all ships
    ships.clear();
}