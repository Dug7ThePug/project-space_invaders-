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

    // Update function
    virtual void update(const float& dt);

protected:
    sf::IntRect _sprite;
};

class Invader : public Ship {
public:
    // Constructors
    Invader();
    Invader(const Invader& inv);
    Invader(sf::IntRect ir, sf::Vector2f pos);

    // Override the Ship update function
    void update(const float& dt) override;
};