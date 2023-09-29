#ifndef GROUPER_H
#define GROUPER_H
#include <math.h>
#include <list>
#include "Enemy.h"

class Grouper : public Enemy {
public:
    Grouper(sf::Vector2f position = sf::Vector2f(0.f,0.f));
    virtual void update(sf::Time dt) override;
    sf::Vector2f handleMovement(sf::Time dt);
private:
    const sf::Vector2f _dimensions{64.f,25.f};

    virtual void move(const sf::Vector2f &movement) override;
    float size = 2.5f;
    float movementSpeed = 100.f;
};
#endif