#ifndef PIRHANA_H
#define PIRHANA_H
#include <math.h>
#include <list>
#include "Enemy.h"
#include "Projectile.h"

class Pirhana : public Enemy {
public:
    /// @brief Holds information on current abduction Status
    /// @enum Status
    enum struct Status
    {
        Targeting,
        Capturing,
        Mutated,
        Neutral,
    };

    /// @brief Shared Pointer to a dynamically allocated Projectile object
    typedef std::shared_ptr<Projectile> missilePtr;

    /// @brief Constructor for Pirhana class
    /// @param position Initial Position
    Pirhana(sf::Vector2f position = sf::Vector2f(0.f,0.f));
    virtual void update(sf::Time dt) override;

    /// @return Abduction Status
    Status getStatus() const;

    /// @brief Set the Abduction Status to non-abducting and Neutral
    void setStatusNeutral();
    virtual void killEntity() override;

    /// @brief Command Pirhana to capture a target at a given position
    /// @param target 
    /// @return True if position is reached, false otherwise
    bool captureTarget(std::shared_ptr<sf::Vector2f> target);
private:
    const sf::Vector2f _dimensions{8.f,6.f};
    void fireMissile();
    Status _status = Status::Neutral;
    sf::Time _missileCooldown = sf::seconds(2.f);
    float _missileSpeed = 200.f;
    const float _missileLifetime = 4.f;
    const sf::Vector2f _missileDimensions{1.f,1.f};
    const sf::Vector2f _missileHitbox{5.f,5.f};
    sf::Clock _cooldownTimer;
    virtual void move(const sf::Vector2f &movement) override;
    virtual sf::Vector2f handleMovement(sf::Time dt) override;
    float size = 2.5f;
    float movementSpeed = 100.f;
    const float _targetingSpeed = 200.f;
    const float _captureSpeed = 75.f;
    const float _mutatedSpeed = 600.f;
};
#endif

/// @class Pirhana
/// @brief An Enemy analagous to a Lander from the original Defender
///
/// Has capabilities of abducting a target. Mutates upon successful capture of a target