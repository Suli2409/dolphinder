#ifndef LASER_H
#define LASER_H
#include <SFML/Graphics.hpp>
#include "Entity.h"

class Laser : public Entity
{
public:
    Laser(){}
    Laser(sf::Vector2f initialVelocity, sf::Vector2f position);
    virtual void update(sf::Time dt) override;
    virtual bool checkCollision(sf::FloatRect targetHitbox) override;
    virtual sf::FloatRect getHitbox() const override;
    ~Laser(){}
private:
    gameObjPtr laser = std::make_shared<GameObject>(GameObject(GameObject::Type::Laser));
    virtual void move(const sf::Vector2f &movement) override;
    sf::Vector2f position;
};

#endif