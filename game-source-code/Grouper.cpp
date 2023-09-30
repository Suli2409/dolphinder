#include "Grouper.h"

Grouper::Grouper(sf::Vector2f position) : Enemy(EnemyType::Grouper)
{   
    _enemy = std::make_shared<GameObject>(GameObject(GameObject::Type::Grouper));
    _gameObjects.push_back(_enemy);
    _enemy->setScale(_dimensions);
    _enemy->setOrigin(_enemy->getScale()/2.f);
    _enemy->setPosition(position);
    _enemy->setScale(-size,size);

    _hitbox.setSize(_dimensions/2.f);
    _hitbox.setOrigin(_hitbox.getSize().x/2,_hitbox.getSize().y/2);
    _hitbox.setPosition(_enemy->getPosition());
}

sf::Vector2f Grouper::handleMovement(sf::Time dt)
{   
    //Move towards player
    _velocity = sf::Vector2f(directionToPlayer().x,0);
    alignEnemy();
    auto movement = _velocity * movementSpeed * dt.asSeconds();
    return movement;
}

void Grouper::update(sf::Time dt)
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

void Grouper::move(const sf::Vector2f &movement)
{
    _enemy->move(movement);
    _hitbox.move(movement);
}

void Grouper::spawnGuppies(int amount)
{
    for(auto i = 0; i < amount; i++){
        auto offsetPosition = _enemy->getPosition();
        offsetPosition.x += _guppyOffset - rand() % _guppyOffset * 2;
        offsetPosition.y += _guppyOffset - rand() % _guppyOffset * 2;
        _childrenEntities.push_back(std::make_shared<Guppy>(Guppy(offsetPosition,getPlayerLocation(),_bounds)));
    }
}

void Grouper::killEntity()
{
    _isDying = true;
    _hitbox.scale(0.f,0.f);
    for(auto iter : _gameObjects){
        iter->scale(0.f,0.f);
    }
    spawnGuppies(4);
}