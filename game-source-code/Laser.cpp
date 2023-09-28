#include "Laser.h"

Laser::Laser(sf::Vector2f initialVelocity, sf::Vector2f position)
{
    _laser = std::make_shared<GameObject>(GameObject(GameObject::Type::Laser));
    _laser->setPosition(position);
    _hitbox.setSize(_laserDimensions);
    _hitbox.setOrigin(_hitbox.getScale()/2.f);
    _hitbox.setPosition(position);
    _velocity = initialVelocity;
    alignLaser();
    _gameObjects.push_back(_laser);
}

Laser::Laser(sf::Vector2f initialVelocity, sf::Vector2f position, GameObject::Type type, float lifetime, sf::Vector2f dimensions)
{
    _laser = std::make_shared<GameObject>(GameObject(type));   
    _laser->setPosition(position);
    _laserDimensions = dimensions;
    _hitbox.setSize(_laserDimensions);
    _hitbox.setOrigin(_hitbox.getScale()/2.f);
    _hitbox.setPosition(position);
    _velocity = initialVelocity;
    alignLaser();   
    _gameObjects.push_back(_laser);
    _lifetime = sf::seconds(lifetime);
}

bool Laser::checkCollision(sf::FloatRect targetHitbox)
{
    return targetHitbox.intersects(_hitbox.getGlobalBounds());
}

void Laser::update(sf::Time dt) 
{ 
    if(_life.getElapsedTime() >= _lifetime)
        killEntity();
    move(_velocity * dt.asSeconds()); 
    wrapAround();
}

sf::FloatRect Laser::getHitbox() const
{
    return _hitbox.getGlobalBounds();
}

void Laser::move(const sf::Vector2f &movement)
{
    _laser->move(movement);
    _hitbox.move(movement);
}

void Laser::wrapAround()
{
    if(_gameObjects.front()->getPosition().x > _bounds->width/2.f){
        move(sf::Vector2f(-_bounds->width,0.f));
    }
    if(_gameObjects.front()->getPosition().x < -_bounds->width/2.f){
        move(sf::Vector2f(_bounds->width,0.f));
    }
}

void Laser::alignLaser()
{
    auto angle = atan2(_velocity.y,_velocity.x) * 180/M_PI;
    _laser->setRotation(angle);
}