#include "Diver.h"

Diver::Diver(sf::Vector2f position)
{ 
    _diver = std::make_shared<GameObject>(GameObject(GameObject::Type::Diver));
    _gameObjects.push_back(_diver);
    _diver->setOrigin(_diver->getScale()/2.f);
    _diver->setPosition(position.x,position.y - _bottomOffset);
    _diver->setScale(-size,size);

    _hitbox.setSize(_dimensions);
    _hitbox.setOrigin(_hitbox.getSize().x/2,_hitbox.getSize().y/2);
    _hitbox.setPosition(_diver->getPosition());
    _hitbox.setScale(size,size);
}

sf::Vector2f Diver::handleMovement(sf::Time dt)
{   
    if(_status == Status::Captured){
        _velocity = _captor - _diver->getPosition();
    } else {
        _velocity.x = 1.f;
        _velocity.y = 0.f;
    }
    auto movement = _velocity * movementSpeed * dt.asSeconds();
    return movement;
}

void Diver::update(sf::Time dt)
{
    if(!_isDying){
        move(handleMovement(dt));
    }
    wrapAround();
}

void Diver::move(const sf::Vector2f &movement)
{
    _diver->move(movement);
    _hitbox.move(movement);
}