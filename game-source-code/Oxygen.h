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
        _tank->setPosition(xPos,_bounds->height/2-floorOffset);
        _tank->setScale(3.f,3.f);
        _hitbox.setSize(_tankDimensions);
        _hitbox.setScale(3.f,3.f);
        _hitbox.setOrigin(_hitbox.getScale()/2.f);
        _hitbox.setPosition(xPos,_bounds->height/2-floorOffset);
        _gameObjects.push_back(_tank);
    }
    virtual void update(sf::Time dt) override
    {
          
    }
    ~Oxygen(){}
private:
    gameObjPtr _tank;
    virtual void move(const sf::Vector2f &movement) override {}
    const float floorOffset = 50.f;
    const sf::Vector2f _tankDimensions{32.f,16.f};
};

#endif