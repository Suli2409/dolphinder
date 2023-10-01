#ifndef DIVER_H
#define DIVER_H
#include "Entity.h"

class Diver : public Entity {
public:
    Diver(sf::Vector2f position = sf::Vector2f(0.f,0.f));
    virtual void update(sf::Time dt) override;
    sf::Vector2f handleMovement(sf::Time dt);
private:
    const sf::Vector2f _dimensions{10.f,8.f};
    gameObjPtr _diver;
    virtual void move(const sf::Vector2f &movement) override;
    float size = 2.5f;
    float movementSpeed = 400.f;
};
#endif