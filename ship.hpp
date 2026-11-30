#pragma once

#include <SFML/Graphics.hpp>

class Ship : public sf::Sprite {
public:
    // Constructors
    Ship();
    Ship(const Ship& s);
    Ship(sf::IntRect ir);

    // Copy assignment operator
    Ship& operator=(const Ship& s) = default;

    // Pure virtual destructor
    virtual ~Ship() = 0;

    // Ship functions
    virtual void update(const float& dt);
    virtual void move_down();

protected:
    sf::IntRect _sprite;
};


class Invader : public Ship {
public:
    // Shared invader movement properties
    static bool direction;
    static float speed;

    // Constructors
    Invader();
    Invader(const Invader& inv);
    Invader(sf::IntRect ir, sf::Vector2f pos);

    // Invader functions
    void update(const float& dt) override;
    void move_down() override;
};