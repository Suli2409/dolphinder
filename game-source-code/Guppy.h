#ifndef GUPPY_H
#define GUPPY_H
#include "Enemy.h"

class Guppy : public Enemy {
public:
    Guppy(sf::Vector2f position = sf::Vector2f(0.f,0.f));
    virtual void update(sf::Time dt) override;
    sf::Vector2f handleMovement(sf::Time dt);
private:
    const sf::Vector2f _dimensions{64.f,25.f};

    virtual void move(const sf::Vector2f &movement) override;
    float size = 1.f;
    float movementSpeed = 300.f;
};
#endif