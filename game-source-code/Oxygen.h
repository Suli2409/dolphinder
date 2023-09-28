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
        _tank->setPosition(xPos,_bounds->height/2-_floorOffset);
        _tank->setScale(3.f,3.f);
        _hitbox.setSize(_tankDimensions);
        _hitbox.setScale(3.f,3.f);
        _hitbox.setOrigin(_hitbox.getScale()/2.f);
        _hitbox.setPosition(xPos,_bounds->height/2-_floorOffset);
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
    const sf::Vector2f _tankDimensions{32.f,16.f};
    const float _movementSpeed = 5.f;
    const float _hoverDamping = 0.9f;
    bool _isFloating = false;
    sf::Clock _hoverClock;
    sf::Time _hoverTime = sf::seconds(0.5f);

    sf::Vector2f hover(sf::Time dt)
    {
        if(_hoverClock.getElapsedTime() >= _hoverTime)
        {
            _isFloating = !_isFloating;
            _velocity.y *= 0.f;
            _hoverClock.restart();
        }
        _velocity *= _hoverDamping;
        _velocity.y += (_isFloating ? 1.f : -1.f);
        auto movement = _velocity * _movementSpeed * dt.asSeconds();
        return movement;
    }
};

#endif