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
private:
    const sf::Vector2f _dimensions{64.f,25.f};
    void alignEnemy();
    void fireMissile();

    const sf::Time _missileCooldown = sf::seconds(2.f);
    const float _missileSpeed = 200.f;
    const float _missileLifetime = 4.f;
    const sf::Vector2f _missileDimensions{5.f,5.f};
    sf::Clock _cooldownTimer;
    bool _hasProjectiles = false;

    virtual void move(const sf::Vector2f &movement) override;
    float size = 2.5f;
    float movementSpeed = 100.f;
};
#endif