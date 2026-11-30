#include "ship.hpp"
#include "game_system.hpp"
#include "game_parameters.hpp"

// Shorter names for the structures
using param = Parameters;
using gs = GameSystem;

// Define static Invader variables
bool Invader::direction = true;
float Invader::speed = param::invader_speed;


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

    setTexture(gs::spritesheet);
    setTextureRect(_sprite);
}

// Shared ship update function
void Ship::update(const float& dt) {
    // Shared ship logic will go here
}

// Default move down function
void Ship::move_down() {
    // Only appropriate derived classes move down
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

// Constructor
Invader::Invader(sf::IntRect ir, sf::Vector2f pos)
    : Ship(ir) {

    // Set origin to centre of sprite
    setOrigin(
        param::sprite_size / 2.f,
        param::sprite_size / 2.f
    );

    // Set starting position
    setPosition(pos);
}

// Update invader movement
void Invader::update(const float& dt) {

    Ship::update(dt);

    // Move horizontally
    move(
        dt * (direction ? 1.f : -1.f) * speed,
        0.f
    );
}

// Move invader down
void Invader::move_down() {

    move(0.f, param::invader_drop);
}