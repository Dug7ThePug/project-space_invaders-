#pragma once

#include <SFML/Graphics.hpp>

class Ship : public sf::Sprite {
public:
    // Constructors
    Ship();
    Ship(const Ship& s);
    Ship(sf::IntRect ir);

    Ship& operator=(const Ship& s) = default;

    // Pure virtual destructor
    virtual ~Ship() = 0;

    // Ship functions
    virtual void update(const float& dt);
    virtual void move_down();
    virtual void explode();

    // Explosion getters
    bool is_exploded() const;
    bool explosion_finished() const;

protected:
    sf::IntRect _sprite;

    bool _exploded = false;
    float _explosion_time = 0.f;
};


class Invader : public Ship {
public:
    // Shared movement properties
    static bool direction;
    static float speed;

    // Constructors
    Invader();
    Invader(const Invader& inv);
    Invader(sf::IntRect ir, sf::Vector2f pos);

    // Invader functions
    void update(const float& dt) override;
    void move_down() override;
    void explode() override;

private:
    float _fire_time;
};


class Player : public Ship {
public:
    // Constructor
    Player();

    // Player update function
    void update(const float& dt) override;

private:
    float _fire_time = 0.f;
};