#include "ship.hpp"
#include "game_system.hpp"
#include "game_parameters.hpp"
#include "bullet.hpp"
#include <cstdlib>

using param = Parameters;
using gs = GameSystem;

// Shared invader movement properties
bool Invader::direction = true;
float Invader::speed = param::invader_speed;

// Generate a random invader firing cooldown
namespace {

    float random_fire_delay() {

        return static_cast<float>(
            param::invader_min_cooldown +
            std::rand() % param::invader_cooldown_range
            );
    }
}


// ====================
// Ship implementation
// ====================

Ship::Ship() = default;

Ship::Ship(const Ship& s) = default;

Ship::Ship(sf::IntRect ir) : sf::Sprite() {

    _sprite = ir;

    setTexture(gs::spritesheet);
    setTextureRect(_sprite);
}

Ship::~Ship() = default;


// Update shared ship behaviour
void Ship::update(const float& dt) {

    if (_exploded) {
        _explosion_time -= dt;
    }
}

// Default move down function
void Ship::move_down() {
    // Player ignores this function
}

// Explode the ship
void Ship::explode() {

    if (_exploded) {
        return;
    }

    setTextureRect(
        sf::IntRect(
            param::explosion_column * param::sprite_size,
            param::explosion_row * param::sprite_size,
            param::sprite_size,
            param::sprite_size
        )
    );

    _exploded = true;

    _explosion_time = param::explosion_duration;
}

// Check whether the ship has exploded
bool Ship::is_exploded() const {

    return _exploded;
}

// Check whether the explosion has finished
bool Ship::explosion_finished() const {

    return _exploded && _explosion_time <= 0.f;
}


// ========================
// Invader implementation
// ========================

Invader::Invader()
    : Ship(), _fire_time(random_fire_delay()) {
}

Invader::Invader(const Invader& inv) = default;

Invader::Invader(sf::IntRect ir, sf::Vector2f pos)
    : Ship(ir), _fire_time(random_fire_delay()) {

    setOrigin(
        param::sprite_size / 2.f,
        param::sprite_size / 2.f
    );

    setPosition(pos);
}

// Update invader
void Invader::update(const float& dt) {

    Ship::update(dt);

    // Exploded invaders cannot move or shoot
    if (is_exploded()) {
        return;
    }

    // Move horizontally
    move(
        dt * (direction ? 1.f : -1.f) * speed,
        0.f
    );

    // Reduce the firing cooldown
    _fire_time -= dt;

    // Fire when the cooldown has finished
    if (_fire_time <= 0.f) {

        sf::Vector2f bullet_position = getPosition();

        bullet_position.y += param::sprite_size / 2.f;

        Bullet::fire(bullet_position, false);

        _fire_time = random_fire_delay();
    }
}

// Move invader down
void Invader::move_down() {

    if (!is_exploded()) {
        move(0.f, param::invader_drop);
    }
}

// Explode invader
void Invader::explode() {

    if (is_exploded()) {
        return;
    }

    Ship::explode();

    // Remaining invaders move faster
    speed += param::invader_acceleration;
}


// =====================
// Player implementation
// =====================

Player::Player()
    : Ship(
        sf::IntRect(
            param::player_column* param::sprite_size,
            param::player_row* param::sprite_size,
            param::sprite_size,
            param::sprite_size
        )
    ) {

    // Set origin to centre of the player
    setOrigin(
        param::sprite_size / 2.f,
        param::sprite_size / 2.f
    );

    // Position player at bottom of the screen
    setPosition(
        param::game_width / 2.f,
        param::game_height -
        static_cast<float>(param::sprite_size)
    );
}

// Update player
void Player::update(const float& dt) {

    Ship::update(dt);

    // Exploded player cannot move or shoot
    if (is_exploded()) {
        return;
    }

    // Move left
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {

        move(-param::player_speed * dt, 0.f);
    }

    // Move right
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {

        move(param::player_speed * dt, 0.f);
    }

    // Prevent player moving off screen
    const float left_edge = param::sprite_size / 2.f;

    const float right_edge =
        param::game_width - param::sprite_size / 2.f;

    if (getPosition().x < left_edge) {

        setPosition(left_edge, getPosition().y);
    }

    if (getPosition().x > right_edge) {

        setPosition(right_edge, getPosition().y);
    }

    // Reduce firing cooldown
    _fire_time -= dt;

    // Fire when spacebar is pressed
    if (_fire_time <= 0.f &&
        sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) {

        sf::Vector2f bullet_position = getPosition();

        bullet_position.y -= param::sprite_size / 2.f;

        Bullet::fire(bullet_position, true);

        _fire_time = param::player_fire_cooldown;
    }
}