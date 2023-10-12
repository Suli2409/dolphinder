#ifndef BOMBER_H
#define BOMBER_H
#include "Enemy.h"
#include "Player.h"

class Bomber : public Enemy {
public:
    /// @brief Bomber Construction with Player reference
    /// @param position 
    /// @param player A pointer to a Player object for handling AI
    Bomber(sf::Vector2f position = sf::Vector2f(0.f,0.f), std::shared_ptr<Player> player = nullptr);
    virtual void update(sf::Time dt) override;
private:
    const sf::Vector2f _dimensions{8.f,6.f};
    void dropBomb();
    virtual sf::Vector2f handleMovement(sf::Time dt) override;
    const sf::Time _bombCooldown = sf::seconds(10.f);
    const float _bombLifetime = 100.f;
    const sf::Vector2f _bombDimensions{2.f,2.f};
    const sf::Vector2f _bombHitbox{40.f,40.f};
    sf::Clock _cooldownTimer;

    virtual void move(const sf::Vector2f &movement) override;
    const float _oscillatingFrequency = 5.f;
    const float _avoidanceDistance = 600.f;
    const float _avoidanceSpeed = 2.f;
    const float _returnToCentreSpeed = 2.f;
    float _horizontalDirection;
    float _oscillatingTimer = 0.f;
    const float size = 3.5f;
    const float movementSpeed = 100.f;
    std::shared_ptr<Player> _player;
};
#endif

/// @class Bomber
/// @brief Enemy with complex movement mechanics, projectile avoidance, and spawns Bombs