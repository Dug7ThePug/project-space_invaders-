#include "ship.hpp"
#include "game_system.hpp"

// Default constructor
Ship::Ship() = default;

// Copy constructor
Ship::Ship(const Ship& s) = default;

// Constructor that takes a texture rectangle
Ship::Ship(sf::IntRect ir) : sf::Sprite() {

    _sprite = ir;

    setTexture(GameSystem::spritesheet);

    setTextureRect(_sprite);
}

// Update function
void Ship::update(const float& dt) {
    // Shared ship logic will go here
}

// Destructor
Ship::~Ship() = default;