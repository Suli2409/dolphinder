#ifndef LASER_H
#define LASER_H
#include <SFML/Graphics.hpp>
#include "Entity.h"
#include "GameObject.h"
#include <math.h>

class Laser : public Entity
{
public:
    Laser(){}
    Laser(sf::Vector2f initialVelocity, sf::Vector2f position);
    Laser(sf::Vector2f initialVelocity, sf::Vector2f position, GameObject::Type type, float lifetime, sf::Vector2f dimensions);
    virtual void update(sf::Time dt) override;
    virtual bool checkCollision(sf::FloatRect targetHitbox) override;
    virtual sf::FloatRect getHitbox() const override;
    ~Laser(){}
private:
    gameObjPtr _laser;
    virtual void move(const sf::Vector2f &movement) override;
    virtual void wrapAround() override;
    void alignLaser();
    sf::Clock _life;
    sf::Time _lifetime = sf::seconds(0.5f);
    sf::Vector2f _laserDimensions = sf::Vector2f(50.f,20.f);
};

#endif