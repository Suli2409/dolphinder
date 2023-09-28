#ifndef OXYGEN_H
#define OXYGEN_H
#include <SFML/Graphics.hpp>
#include "Entity.h"
#include "GameObject.h"

class Oxygen : public Entity
{
public:
    Oxygen(float xPos, sf::FloatRect bounds)
    {
        setBounds(bounds);
        _tank = std::make_shared<GameObject>(GameObject(GameObject::Type::Oxygen));
        _tank->setPosition(xPos,_bounds->height-floorOffset);
        _hitbox.setSize(_tankDimensions);
        _hitbox.setOrigin(_hitbox.getScale()/2.f);
        _hitbox.setPosition(xPos,_bounds->height-floorOffset);
        _gameObjects.push_back(_tank);
    }
    virtual void update(sf::Time dt) override {}
    ~Oxygen(){}
private:
    gameObjPtr _tank;
    virtual void move(const sf::Vector2f &movement) override {}
    const float floorOffset = 10.f;
    const sf::Vector2f _tankDimensions{10.f,10.f};
};

#endif