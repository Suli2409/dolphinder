#ifndef OXYGEN_H
#define OXYGEN_H
#include <SFML/Graphics.hpp>
#include <math.h>
#include "Entity.h"
#include "GameObject.h"

class Oxygen : public Entity
{
public:
    /// @brief Constructor for the Oxygen class.
    /// @param xPos The initial x-position of the oxygen.
    /// @param bounds The bounding rectangle for the oxygen entity.
    Oxygen(float xPos, sf::FloatRect bounds);
    virtual void update(sf::Time dt) override;
    ~Oxygen(){}
private:
    gameObjPtr _tank;
    virtual void move(const sf::Vector2f &movement) override;
    const float _floorOffset = 50.f;
    const float _size = 3.f;
    const sf::Vector2f _tankDimensions{16.f,32.f};
    const float _movementSpeed = 20.f;
    const float _hoverFrequency = 5.f;
    float _hoverTimer = 0;

    sf::Vector2f hover(sf::Time dt);
};

#endif

/// @class Oxygen
/// @brief Represents an Oxygen tank in the game.
///
/// The Oxygen class inherits from Entity and is analogous to Fuel.