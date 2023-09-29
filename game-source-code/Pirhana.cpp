#include "Pirhana.h"

Pirhana::Pirhana(sf::Vector2f position)
{   
    _enemy = std::make_shared<GameObject>(GameObject(GameObject::Type::Pirhana));
    _gameObjects.push_back(_enemy);
    _allGameObjects.push_back(_enemy);
    _enemy->setScale(_dimensions);
    _enemy->setOrigin(_enemy->getScale()/2.f);
    _enemy->setPosition(position);
    _enemy->setScale(-size,size);

    _hitbox.setFillColor(sf::Color::Red);
    _hitbox.setSize(_dimensions/2.f);
    _hitbox.setOrigin(_hitbox.getSize().x/2,_hitbox.getSize().y/2);
    _hitbox.setPosition(_enemy->getPosition());
}

sf::Vector2f Pirhana::handleMovement(sf::Time dt)
{   
    //Move towards player
    _velocity = directionToPlayer();

    alignEnemy();
    auto movement = _velocity * movementSpeed * dt.asSeconds();
    return movement;
}

void Pirhana::alignEnemy()
{
    _enemy->setRotation(atan2(_velocity.y,_velocity.x) * 180 / M_PI);
    if(_enemy->getRotation() > 90 && _enemy->getRotation() < 270){
        _enemy->setScale((_enemy->getScale().x),abs(_enemy->getScale().y)* -1);
    }else{
        _enemy->setScale((_enemy->getScale().x),abs(_enemy->getScale().y));
    }
}

void Pirhana::update(sf::Time dt)
{
    _childrenEntities.erase(std::remove_if(_childrenEntities.begin(),_childrenEntities.end(),
        [](entityPtr child)
        {
            auto dead = !(child->getAlive());
            if(dead){
                child.reset();
            }
            return dead; 
        }
        ), _childrenEntities.end());
    if(!_isDying){
        move(handleMovement(dt));
        fireMissile();
    }
    checkBounds();
    wrapAround();

    for(auto iter : _childrenEntities){
        iter->update(dt);
    }

    if(_isDying && _childrenEntities.size() == 0){
        setDead();
    }
}

void Pirhana::fireMissile()
{   
    auto missileDirection = directionToPlayer();
    if(_cooldownTimer.getElapsedTime() >= _missileCooldown){
    _childrenEntities.push_back(std::make_shared<Laser>(Laser(missileDirection * _missileSpeed, _enemy->getPosition(), GameObject::Type::Missile, _missileLifetime, _missileDimensions)));
    _childrenEntities.back()->setBounds(*_bounds);
    _allGameObjects.push_back(_childrenEntities.back()->getObjects().back());
    _cooldownTimer.restart();
    }
}

void Pirhana::move(const sf::Vector2f &movement)
{
    _enemy->move(movement);
    _hitbox.move(movement);
}