#ifndef GUPPY_H
#define GUPPY_H
#include "Enemy.h"

class Guppy : public Enemy {
public:
    /// @brief Constructor for the Guppy class.
    /// @param position The initial position vector of the Guppy.
    /// @param playerLocation A shared pointer to the player's location vector.
    /// @param bounds A shared pointer to the collision boundaries for the Guppy
    Guppy(sf::Vector2f position = sf::Vector2f(0.f,0.f), std::shared_ptr<sf::Vector2f> playerLocation = std::make_shared<sf::Vector2f>(sf::Vector2f(0,0)), std::shared_ptr<sf::FloatRect> bounds = std::make_shared<sf::FloatRect>(sf::FloatRect{-FLT_MAX/2,-FLT_MAX/2,FLT_MAX,FLT_MAX}));
    virtual void update(sf::Time dt) override;
private:
    const sf::Vector2f _dimensions{10.f,8.f};

    virtual void move(const sf::Vector2f &movement) override;
    virtual sf::Vector2f handleMovement(sf::Time dt) override;
    float size = 2.5f;
    float movementSpeed = 400.f;
};
#endif

/// @class Guppy
/// @brief Represents a Guppy enemy in the game. Analgous to swarmers
///
/// A Guppy Enemy which follows the Player trying to make contact