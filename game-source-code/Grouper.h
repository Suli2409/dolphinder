#ifndef GROUPER_H
#define GROUPER_H
#include "Enemy.h"
#include "Guppy.h"

class Grouper : public Enemy {
public:
    /// @brief Constructor for the Grouper class
    /// @param position Inital position
    Grouper(sf::Vector2f position = sf::Vector2f(0.f,0.f));
    virtual void update(sf::Time dt) override;
    virtual void killEntity() override;
private:
    const sf::Vector2f _dimensions{64.f,32.f};
    const int _guppyOffset = 75;
    virtual void move(const sf::Vector2f &movement) override;
    void spawnGuppies(int amount);
    virtual sf::Vector2f handleMovement(sf::Time dt) override;
    float size = 2.f;
    float movementSpeed = 40.f;
};
#endif

/// @class Grouper
/// @brief An Enemy analagous to a Pod. Splits into multiple Guppy Enemies upon being killed.