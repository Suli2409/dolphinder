#include "Laser.h"

Laser::Laser(sf::Vector2f initialVelocity, sf::Vector2f position)
{
    laser->setPosition(position);
    hitbox.setSize(_laserDimensions);
    hitbox.setOrigin(hitbox.getScale()/2.f);
    hitbox.setPosition(position);
    velocity = initialVelocity;
    _gameObjects.push_back(laser);
}

bool Laser::checkCollision(sf::FloatRect targetHitbox)
{
    return targetHitbox.intersects(hitbox.getGlobalBounds());
}

void Laser::update(sf::Time dt) 
{ 
    if(life.getElapsedTime() >= lifetime)
        setDead();
    move(velocity * dt.asSeconds()); 
    wrapAround();
}

sf::FloatRect Laser::getHitbox() const
{
    return hitbox.getGlobalBounds();
}

void Laser::move(const sf::Vector2f &movement)
{
    laser->move(movement);
    hitbox.move(movement);
}

void Laser::wrapAround()
{
    if(abs(laser->getPosition().x) >= bounds->width/2){
        move(sf::Vector2f((laser->getPosition().x)*-2,0.f));
    }
}