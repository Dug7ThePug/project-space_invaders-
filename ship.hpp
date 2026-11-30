#pragma once

#include <SFML/Graphics.hpp>

class Ship : public sf::Sprite {
public:
    // Default constructor
    Ship();

    // Copy constructor
    Ship(const Ship& s);

    // Copy assignment operator
    Ship& operator=(const Ship& s) = default;

    // Constructor that takes a texture rectangle
    Ship(sf::IntRect ir);

    // Pure virtual destructor
    virtual ~Ship() = 0;

    // Update function
    virtual void update(const float& dt);

protected:
    sf::IntRect _sprite;
};