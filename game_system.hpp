#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "ship.hpp"

struct GameSystem {

    // Shared game texture
    static sf::Texture spritesheet;

    // Vector of shared pointers to ships
    static std::vector<std::shared_ptr<Ship>> ships;

    // Game system functions
    static bool init();
    static void clean();
    static void update(const float& dt);
    static void render(sf::RenderWindow& window);

private:
    // Temporary sprite used to test the sprite sheet
    static sf::Sprite _invader;
};