#include "Projectile.h"

Projectile::Projectile(sf::Vector2f initialVelocity, sf::Vector2f position)
{
    _laser = std::make_shared<GameObject>(GameObject(GameObject::Type::Laser));
    _laser->setOrigin(_laser->getScale()/2.f);
    _laser->setPosition(position);
    _laser->setScale(_laserDimensions);
    _hitbox.setSize(_laserDimensions);
    _hitbox.setOrigin(_hitbox.getSize()/2.f);
    _hitbox.setPosition(position);
    _velocity = initialVelocity;
    alignLaser();
    _gameObjects.push_back(_laser);
}

Projectile::Projectile(sf::Vector2f initialVelocity, sf::Vector2f position, GameObject::Type type, float lifetime, sf::Vector2f dimensions, sf::Vector2f hitboxDimensions) : _laserDimensions(dimensions), _hitboxDimensions(hitboxDimensions)
{
    _laser = std::make_shared<GameObject>(GameObject(type));
    _laser->setScale(_laserDimensions);
    _laser->setOrigin(_laser->getScale()/2.f);
    _laser->setPosition(position);
    _hitbox.setSize(_hitboxDimensions);
    _hitbox.setOrigin(_hitbox.getSize()/2.f);
    _hitbox.setPosition(position);
    _velocity = initialVelocity;
    alignLaser();   
    _gameObjects.push_back(_laser);
    _lifetime = sf::seconds(lifetime);
}

void Projectile::update(sf::Time dt) 
{ 
    if(_life.getElapsedTime() >= _lifetime)
        killEntity();
    move(_velocity * dt.asSeconds()); 
    wrapAround();
}

void Projectile::move(const sf::Vector2f &movement)
{
    _laser->move(movement);
    _hitbox.move(movement);
}

void Projectile::alignLaser()
{
    auto angle = atan2(_velocity.y,_velocity.x) * 180/M_PI;
    _laser->setRotation(angle);
}