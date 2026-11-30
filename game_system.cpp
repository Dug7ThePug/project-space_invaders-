#include "game_system.hpp"
#include "game_parameters.hpp"
#include <iostream>

// Shorter name for Parameters
using param = Parameters;

// Define static members
sf::Texture GameSystem::spritesheet;
std::vector<std::shared_ptr<Ship>> GameSystem::ships;

bool GameSystem::init() {

    // Load the sprite sheet
    if (!spritesheet.loadFromFile("res/img/invaders_sheet.png")) {
        std::cerr << "Failed to load spritesheet!" << std::endl;
        return false;
    }

    // Initialise invader movement
    Invader::direction = true;
    Invader::speed = param::invader_speed;

    // Calculate starting horizontal position
    const float start_x =
        (param::game_width -
            (param::columns - 1) * param::horizontal_spacing) / 2.f;

    // Create rows of invaders
    for (int r = 0; r < param::rows; ++r) {

        // Select a different sprite for each row
        sf::IntRect rect(
            r * 2 * param::sprite_size,
            0,
            param::sprite_size,
            param::sprite_size
        );

        // Create columns of invaders
        for (int c = 0; c < param::columns; ++c) {

            // Calculate invader position
            sf::Vector2f position(
                start_x + c * param::horizontal_spacing,
                param::start_y + r * param::vertical_spacing
            );

            // Create the invader
            auto inv = std::make_shared<Invader>(
                rect,
                position
            );

            // Add the invader to the vector
            ships.push_back(inv);
        }
    }

    return true;
}

void GameSystem::update(const float& dt) {

    // Update every ship
    for (std::shared_ptr<Ship>& ship : ships) {
        ship->update(dt);
    }

    // Stop if there are no ships
    if (ships.empty()) {
        return;
    }

    // Find the leftmost and rightmost positions
    float leftmost = ships.front()->getPosition().x;
    float rightmost = leftmost;

    for (const std::shared_ptr<Ship>& ship : ships) {

        float x = ship->getPosition().x;

        if (x < leftmost) {
            leftmost = x;
        }

        if (x > rightmost) {
            rightmost = x;
        }
    }

    // Calculate screen boundaries
    const float left_edge = param::sprite_size / 2.f;

    const float right_edge =
        param::game_width - param::sprite_size / 2.f;

    // Check whether the formation reached an edge
    bool hit_right =
        Invader::direction && rightmost >= right_edge;

    bool hit_left =
        !Invader::direction && leftmost <= left_edge;

    if (hit_right || hit_left) {

        // Correct any movement beyond the boundary
        float correction = hit_right
            ? right_edge - rightmost
            : left_edge - leftmost;

        // Reverse direction
        Invader::direction = !Invader::direction;

        // Increase movement speed
        Invader::speed += param::invader_acceleration;

        // Move every invader down
        for (std::shared_ptr<Ship>& ship : ships) {

            ship->move(correction, 0.f);
            ship->move_down();
        }
    }
}

void GameSystem::render(sf::RenderWindow& window) {

    // Render every ship
    for (const std::shared_ptr<Ship>& ship : ships) {
        window.draw(*ship);
    }
}

void GameSystem::clean() {

    // Release ownership of each ship
    for (std::shared_ptr<Ship>& ship : ships) {
        ship.reset();
    }

    // Clear the vector
    ships.clear();
}