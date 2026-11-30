#include "game_system.hpp"
#include "game_parameters.hpp"
#include "bullet.hpp"

#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <ctime>

using param = Parameters;

// Define static members
sf::Texture GameSystem::spritesheet;

std::vector<std::shared_ptr<Ship>> GameSystem::ships;


// ====================
// Initialise game
// ====================

bool GameSystem::init() {

    // Load sprite sheet
    if (!spritesheet.loadFromFile(
        "res/img/invaders_sheet.png")) {

        std::cerr << "Failed to load spritesheet!"
            << std::endl;

        return false;
    }

    // Initialise random number generator
    std::srand(
        static_cast<unsigned int>(std::time(nullptr))
    );

    // Create game objects
    reset();

    return true;
}


// ====================
// Reset game
// ====================

void GameSystem::reset() {

    // Remove previous ships
    clean();

    // Reset invader movement
    Invader::direction = true;
    Invader::speed = param::invader_speed;

    // Initialise the bullet pool
    Bullet::init();

    // Create the player FIRST
    auto player = std::make_shared<Player>();

    ships.push_back(player);

    // Calculate formation starting position
    const float start_x =
        (param::game_width -
            (param::columns - 1) *
            param::horizontal_spacing) / 2.f;

    // Create invader rows
    for (int r = 0; r < param::rows; ++r) {

        sf::IntRect rect(
            r * 2 * param::sprite_size,
            0,
            param::sprite_size,
            param::sprite_size
        );

        // Create invader columns
        for (int c = 0; c < param::columns; ++c) {

            sf::Vector2f position(
                start_x + c * param::horizontal_spacing,
                param::start_y +
                r * param::vertical_spacing
            );

            auto inv =
                std::make_shared<Invader>(rect, position);

            ships.push_back(inv);
        }
    }
}


// ====================
// Update game
// ====================

void GameSystem::update(const float& dt) {

    if (ships.empty()) {
        return;
    }

    // Update player and all invaders
    for (std::shared_ptr<Ship>& ship : ships) {

        ship->update(dt);
    }

    // Find formation boundaries
    float leftmost = 0.f;
    float rightmost = 0.f;

    bool found_invader = false;

    // Start at index 1 to exclude the player
    for (std::size_t i = 1; i < ships.size(); ++i) {

        // Ignore exploded invaders
        if (ships[i]->is_exploded()) {
            continue;
        }

        float x = ships[i]->getPosition().x;

        if (!found_invader) {

            leftmost = x;
            rightmost = x;
            found_invader = true;
        }
        else {

            if (x < leftmost) {
                leftmost = x;
            }

            if (x > rightmost) {
                rightmost = x;
            }
        }
    }

    // Check formation boundaries
    if (found_invader) {

        const float left_edge =
            param::sprite_size / 2.f;

        const float right_edge =
            param::game_width - param::sprite_size / 2.f;

        bool hit_right =
            Invader::direction &&
            rightmost >= right_edge;

        bool hit_left =
            !Invader::direction &&
            leftmost <= left_edge;

        if (hit_right || hit_left) {

            // Correct movement beyond the screen
            float correction = hit_right
                ? right_edge - rightmost
                : left_edge - leftmost;

            // Reverse direction
            Invader::direction = !Invader::direction;

            // Increase speed
            Invader::speed += param::invader_acceleration;

            // Move only living invaders
            for (std::size_t i = 1; i < ships.size(); ++i) {

                if (!ships[i]->is_exploded()) {

                    ships[i]->move(correction, 0.f);

                    ships[i]->move_down();
                }
            }
        }
    }

    // Check if invaders have reached the player's row
    for (std::size_t i = 1; i < ships.size(); ++i) {

        if (!ships[i]->is_exploded() &&
            ships[i]->getPosition().y +
            param::sprite_size / 2.f >=
            ships[0]->getPosition().y -
            param::sprite_size / 2.f) {

            ships[0]->explode();
            break;
        }
    }

    // Update bullets and check collisions
    Bullet::update(dt);

    // Remove invaders whose explosions have finished
    // Begin at index 1 so the player is not removed
    ships.erase(

        std::remove_if(
            ships.begin() + 1,
            ships.end(),

            [](const std::shared_ptr<Ship>& ship) {

                return ship->explosion_finished();
            }
        ),

        ships.end()
    );

    // Reset when the player's explosion finishes
    if (ships[0]->explosion_finished()) {

        reset();
        return;
    }

    // Reset when all invaders are destroyed
    if (ships.size() == 1 &&
        !ships[0]->is_exploded()) {

        reset();
    }
}


// ====================
// Render game
// ====================

void GameSystem::render(sf::RenderWindow& window) {

    // Draw player, invaders and explosions
    for (const std::shared_ptr<Ship>& ship : ships) {

        window.draw(*ship);
    }

    // Draw all active bullets
    Bullet::render(window);
}


// ====================
// Clean up
// ====================

void GameSystem::clean() {

    // Release each shared pointer
    for (std::shared_ptr<Ship>& ship : ships) {

        ship.reset();
    }

    // Clear the vector
    ships.clear();
}