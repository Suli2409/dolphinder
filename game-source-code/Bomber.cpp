#include "Bomber.h"

Bomber::Bomber(sf::Vector2f position, std::shared_ptr<sf::Vector2f> playerLocation, std::shared_ptr<sf::FloatRect> bounds) : Enemy(EnemyType::Bomber)
{   
    setBounds(*bounds);
    setPlayerLocation(playerLocation);
    _enemy = std::make_shared<GameObject>(GameObject(GameObject::Type::Bomber));
    _gameObjects.push_back(_enemy);
    _enemy->setOrigin(_enemy->getScale()/2.f);
    _enemy->setPosition(position);
    _enemy->setScale(-size,size);

    _hitbox.setSize(_dimensions);
    _hitbox.setOrigin(_hitbox.getSize().x/2,_hitbox.getSize().y/2);
    _hitbox.setPosition(_enemy->getPosition());
    _hitbox.setScale(size,size);
}

sf::Vector2f Bomber::handleMovement(sf::Time dt)
{   
    //Move towards player
    _velocity = directionToPlayer();
    alignEnemy();
    auto movement = _velocity * movementSpeed * dt.asSeconds();
    return movement;
}

void Bomber::update(sf::Time dt)
{
    if(!_isDying){
        move(handleMovement(dt));
    }
    checkBounds();
    wrapAround();

    if(_isDying && _childrenEntities.size() == 0){
        setDead();
    }
}

void Bomber::move(const sf::Vector2f &movement)
{
    _enemy->move(movement);
    _hitbox.move(movement);
}