#include "Entity.h"

sf::FloatRect Entity::getHitbox() const
{
    return _hitbox.getGlobalBounds();
}

bool Entity::checkCollision(sf::FloatRect targetHitbox)
{
    return targetHitbox.intersects(_hitbox.getGlobalBounds());
}

std::vector<Entity::gameObjPtr>& Entity::getObjects()
{
     return _gameObjects; 
}

void Entity::wrapAround()
{
    if(_gameObjects.front()->getPosition().x > _bounds->width/2.f){
        move(sf::Vector2f(-_bounds->width,0.f));
    }
    if(_gameObjects.front()->getPosition().x < -_bounds->width/2.f){
        move(sf::Vector2f(_bounds->width,0.f));
    }
}

void Entity::killEntity()
{
    _isDying = true;
    _hitbox.scale(0.f,0.f);
    _isAlive = false;
}

void Entity::setDead()
{ 
    _isAlive = false; 
}

bool Entity::getAlive()
{
    return _isAlive; 
}

void Entity::setBounds(sf::FloatRect& currBounds)
{
     _bounds = std::make_shared<sf::FloatRect>(sf::FloatRect(currBounds));
}