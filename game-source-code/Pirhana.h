#ifndef PIRHANA_H
#define PIRHANA_H
#include <math.h>
#include <list>
#include "Enemy.h"
#include "Laser.h"

class Pirhana : public Enemy {
public:
    typedef std::shared_ptr<Laser> missilePtr;
    Pirhana(sf::Vector2f position = sf::Vector2f(0.f,0.f));
    virtual void update(sf::Time dt) override;
    sf::Vector2f handleMovement(sf::Time dt);
    //Returns true if target reached
    bool moveToTarget(sf::Vector2f& target);
private:
    const sf::Vector2f _dimensions{8.f,6.f};
    void fireMissile();

    const sf::Time _missileCooldown = sf::seconds(2.f);
    const float _missileSpeed = 200.f;
    const float _missileLifetime = 4.f;
    const sf::Vector2f _missileDimensions{1.f,1.f};
    const sf::Vector2f _missileHitbox{5.f,5.f};
    sf::Clock _cooldownTimer;
    bool _movingToTarget = false;
    virtual void move(const sf::Vector2f &movement) override;
    float size = 2.5f;
    float movementSpeed = 100.f;
};
#endif