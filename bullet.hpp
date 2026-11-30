#pragma once

#include <SFML/Graphics.hpp>
#include <cstddef>
#include "game_parameters.hpp"

class Bullet : public sf::Sprite {
public:
    // Static bullet pool functions
    static void init();
    static void update(const float& dt);
    static void render(sf::RenderWindow& window);
    static void fire(const sf::Vector2f& pos, bool mode);

    ~Bullet() = default;

protected:
    // Prevent external bullet construction
    Bullet();

    // Individual bullet functions
    void _update(const float& dt);
    void _deactivate();

    // True = player bullet
    // False = invader bullet
    bool _mode = false;

    // Whether the bullet is currently in use
    bool _active = false;

    // Shared bullet pool
    static std::size_t _bullet_pointer;

    static Bullet _bullets[Parameters::bullet_pool_size];
};