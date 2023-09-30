#ifndef OXYGEN_H
#define OXYGEN_H
#include <SFML/Graphics.hpp>
#include <math.h>
#include "Entity.h"
#include "GameObject.h"

class Oxygen : public Entity
{
public:
    Oxygen(float xPos, sf::FloatRect bounds)
    {
        setBounds(bounds);
        _tank = std::make_shared<GameObject>(GameObject(GameObject::Type::Oxygen));
        _tank->setPosition(xPos,_bounds->height/2-_floorOffset);
        _tank->setScale(_size,_size);
        _hitbox.setSize(_tankDimensions);
        _hitbox.setOrigin(_hitbox.getSize()/2.f);
        _hitbox.setPosition(_tank->getPosition());
        _gameObjects.push_back(_tank);
    }
    virtual void update(sf::Time dt) override
    {
        move(hover(dt));
    }
    ~Oxygen(){}
private:
    gameObjPtr _tank;
    virtual void move(const sf::Vector2f &movement) override 
    {
        _tank->move(movement);
        _hitbox.move(movement);
    }
    const float _floorOffset = 50.f;
    const float _size = 3.f;
    const sf::Vector2f _tankDimensions{16.f,32.f};
    const float _movementSpeed = 20.f;
    const float _hoverFrequency = 5.f;
    float _hoverTimer = 0;

    sf::Vector2f hover(sf::Time dt)
    {
        _velocity.y = sin(_hoverTimer*_hoverFrequency);
        _hoverTimer += dt.asSeconds();
        auto movement = _velocity * _movementSpeed * dt.asSeconds();
        return movement;
    }
};

#endif