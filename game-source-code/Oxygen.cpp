#include "Oxygen.h"

Oxygen::Oxygen(float xPos, sf::FloatRect bounds)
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

void Oxygen::update(sf::Time dt)
{
    move(hover(dt));
}

void Oxygen::move(const sf::Vector2f &movement) 
{
    _tank->move(movement);
    _hitbox.move(movement);
}

sf::Vector2f Oxygen::hover(sf::Time dt)
{
    _velocity.y = sin(_hoverTimer*_hoverFrequency);
    _hoverTimer += dt.asSeconds();
    auto movement = _velocity * _movementSpeed * dt.asSeconds();
    return movement;
}