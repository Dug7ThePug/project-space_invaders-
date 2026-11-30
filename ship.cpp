#include "ship.hpp"
#include "game_system.hpp"
#include "game_parameters.hpp"

// ====================
// Ship implementation
// ====================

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

// Shared ship update function
void Ship::update(const float& dt) {
    // Shared ship logic will go here
}

// Destructor
Ship::~Ship() = default;


// =======================
// Invader implementation
// =======================

// Default constructor
Invader::Invader() : Ship() {}

// Copy constructor
Invader::Invader(const Invader& inv) : Ship(inv) {}

// Constructor that takes a texture rectangle and position
Invader::Invader(sf::IntRect ir, sf::Vector2f pos) : Ship(ir) {

    // Set origin to the centre of the sprite
    setOrigin(
        Parameters::sprite_size / 2.f,
        Parameters::sprite_size / 2.f
    );

    // Set starting position
    setPosition(pos);
}

// Invader update function
void Invader::update(const float& dt) {
    Ship::update(dt);
}