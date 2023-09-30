#ifndef BOMBER_H
#define BOMBER_H
#include "Enemy.h"

class Bomber : public Enemy {
public:
    Bomber(sf::Vector2f position = sf::Vector2f(0.f,0.f));
    virtual void update(sf::Time dt) override;
    sf::Vector2f handleMovement(sf::Time dt);
private:
    const sf::Vector2f _dimensions{8.f,6.f};
    void dropBomb();

    const sf::Time _bombCooldown = sf::seconds(10.f);
    const float _bombLifetime = 100.f;
    const sf::Vector2f _bombDimensions{5.f,5.f};
    sf::Clock _cooldownTimer;

    virtual void move(const sf::Vector2f &movement) override;
    float size = 3.5f;
    float movementSpeed = 100.f;
};
#endif