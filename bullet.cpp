#include "bullet.hpp"
#include "game_system.hpp"

using param = Parameters;
using gs = GameSystem;

// Define the static bullet pool
std::size_t Bullet::_bullet_pointer = 0;

Bullet Bullet::_bullets[param::bullet_pool_size];

// Constructor
Bullet::Bullet() {}

// Initialise the bullet pool
void Bullet::init() {

    _bullet_pointer = 0;

    // Make the player's bullet sprite white
    sf::Image image = gs::spritesheet.copyToImage();

    for (int y = 0; y < param::sprite_size; ++y) {

        for (int x = 0; x < param::sprite_size; ++x) {

            unsigned int px =
                param::player_bullet_column *
                param::sprite_size + x;

            unsigned int py =
                param::bullet_row *
                param::sprite_size + y;

            sf::Color pixel = image.getPixel(px, py);

            if (pixel.a != 0) {
                pixel.r = 255;
                pixel.g = 255;
                pixel.b = 255;

                image.setPixel(px, py, pixel);
            }
        }
    }

    // Update the existing shared texture
    gs::spritesheet.update(image);

    // Initialise every bullet
    for (int i = 0; i < param::bullet_pool_size; ++i) {

        _bullets[i].setTexture(gs::spritesheet);

        _bullets[i].setOrigin(
            param::sprite_size / 2.f,
            param::sprite_size / 2.f
        );

        _bullets[i]._deactivate();
    }
}

// Fire a bullet
void Bullet::fire(const sf::Vector2f& pos, bool mode) {

    // Search for an available bullet
    for (int i = 0; i < param::bullet_pool_size; ++i) {

        Bullet& bullet = _bullets[_bullet_pointer];

        // Move to the next pool index
        _bullet_pointer =
            (_bullet_pointer + 1) % param::bullet_pool_size;

        // Skip bullets already in use
        if (bullet._active) {
            continue;
        }

        int column = mode
            ? param::player_bullet_column
            : param::invader_bullet_column;

        // Select the correct bullet sprite
        bullet.setTextureRect(
            sf::IntRect(
                column * param::sprite_size,
                param::bullet_row * param::sprite_size,
                param::sprite_size,
                param::sprite_size
            )
        );

        // Position the bullet
        bullet.setPosition(pos);

        bullet._mode = mode;
        bullet._active = true;

        return;
    }
}

// Update every active bullet
void Bullet::update(const float& dt) {

    for (int i = 0; i < param::bullet_pool_size; ++i) {

        if (_bullets[i]._active) {
            _bullets[i]._update(dt);
        }
    }
}

// Render every active bullet
void Bullet::render(sf::RenderWindow& window) {

    for (int i = 0; i < param::bullet_pool_size; ++i) {

        if (_bullets[i]._active) {
            window.draw(_bullets[i]);
        }
    }
}

// Update an individual bullet
void Bullet::_update(const float& dt) {

    // Move upwards or downwards
    move(
        0.f,
        dt * param::bullet_speed *
        (_mode ? -1.f : 1.f)
    );

    // Deactivate bullets that leave the screen
    if (getPosition().y < -param::sprite_size ||
        getPosition().y >
        param::game_height + param::sprite_size) {

        _deactivate();
        return;
    }

    // Ensure the player exists
    if (gs::ships.empty()) {
        return;
    }

    // Get bullet collision rectangle
    const sf::FloatRect bounding_box = getGlobalBounds();

    // The player is always the first ship
    const std::shared_ptr<Ship>& player = gs::ships[0];

    // Check collisions against every ship
    for (const std::shared_ptr<Ship>& s : gs::ships) {

        // Player bullets ignore the player
        if (_mode && s == player) {
            continue;
        }

        // Invader bullets ignore other invaders
        if (!_mode && s != player) {
            continue;
        }

        // Ignore ships that have already exploded
        if (s->is_exploded()) {
            continue;
        }

        // Check for a collision
        if (s->getGlobalBounds().intersects(bounding_box)) {

            s->explode();

            _deactivate();

            return;
        }
    }
}

// Return a bullet to the pool
void Bullet::_deactivate() {

    _active = false;

    setPosition(
        param::inactive_position,
        param::inactive_position
    );
}