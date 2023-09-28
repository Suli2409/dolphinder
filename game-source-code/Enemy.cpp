#include "Enemy.h"

Enemy::Enemy(sf::Vector2f position)
{
    _gameObjects.push_back(pirhana);
    pirhana->setScale(_dimensions);
    pirhana->setOrigin(pirhana->getScale()/2.f);
    pirhana->setPosition(position);
    pirhana->setScale(-size,size);

    _hitbox.setFillColor(sf::Color::Red);
    _hitbox.setSize(_dimensions/2.f);
    _hitbox.setOrigin(_hitbox.getSize().x/2,_hitbox.getSize().y/2);
    _hitbox.setPosition(pirhana->getPosition());
}

sf::Vector2f Enemy::handleMovement(sf::Time dt)
{   
    //Move towards player
    _velocity = directionToPlayer();

    alignEnemy();
    auto movement = _velocity * movementSpeed * dt.asSeconds();
    return movement;
}

void Enemy::alignEnemy()
{
    pirhana->setRotation(atan2(_velocity.y,_velocity.x) * 180 / M_PI);
    if(pirhana->getRotation() > 90 && pirhana->getRotation() < 270){
        pirhana->setScale((pirhana->getScale().x),abs(pirhana->getScale().y)* -1);
    }else{
        pirhana->setScale((pirhana->getScale().x),abs(pirhana->getScale().y));
    }
}

void Enemy::update(sf::Time dt)
{
    _missiles.erase(std::remove_if(_missiles.begin(),_missiles.end(),
        [](missilePtr missile)
        {
            auto dead = !(missile->getAlive());
            if(dead){
                missile.reset();
            }
            return dead; 
        }
        ), _missiles.end());
    checkBounds();
    wrapAround();
    if(!_isDying){
        move(handleMovement(dt));
        fireMissile();
    }

    for(auto iter : _missiles){
        iter->update(dt);
    }

    if(_isDying && _missiles.size() == 0){
        setDead();
    }
}

sf::FloatRect Enemy::getHitbox() const
{
    return _hitbox.getGlobalBounds();
}

bool Enemy::checkCollision(sf::FloatRect targetHitbox)
{
    return targetHitbox.intersects(_hitbox.getGlobalBounds());
}

void Enemy::checkBounds(){
    auto entityBounds = _hitbox.getGlobalBounds();
    auto boundsOffset = entityBounds.getSize().y*2.f;
    auto boundSize = _bounds->height;
    auto entityHeight = entityBounds.height;
    if(pirhana->getPosition().y <= (_bounds->top + boundsOffset)){
        _velocity = sf::Vector2f(_velocity.x,-_velocity.y);
        move(sf::Vector2f(0.f,(_bounds->top + boundsOffset) - entityBounds.top));
    }
     else if(entityBounds.top + entityHeight >= (_bounds->top + boundSize - boundsOffset)){
        _velocity = sf::Vector2f(_velocity.x,-_velocity.y);
        move(sf::Vector2f(0.f,((_bounds->top + boundSize - boundsOffset) - (entityBounds.top + entityHeight))));
    }
}

void Enemy::move(const sf::Vector2f &movement)
{
    pirhana->move(movement);
    _hitbox.move(movement);
}

void Enemy::wrapAround()
{   
    if(_gameObjects.front()->getPosition().x > _bounds->width/2.f){
        move(sf::Vector2f(-_bounds->width,0.f));
    }
    if(_gameObjects.front()->getPosition().x < -_bounds->width/2.f){
        move(sf::Vector2f(_bounds->width,0.f));
    }
}

std::vector<Entity::gameObjPtr>& Enemy::getObjects()
{
    _gameObjectsMissiles = _gameObjects;
    for(auto missileIter : _missiles){
        _gameObjectsMissiles.push_back(missileIter->getObjects().back());
    }
    return _gameObjectsMissiles;
}

void Enemy::fireMissile()
{   
    auto missileDirection = directionToPlayer();
    if(_cooldownTimer.getElapsedTime() >= _missileCooldown){
    _missiles.push_back(std::make_shared<Laser>(Laser(missileDirection * _missileSpeed, pirhana->getPosition(), GameObject::Type::Missile, _missileLifetime, _missileDimensions)));
    _missiles.back()->setBounds(*_bounds);
    _cooldownTimer.restart();
    }
}

void Enemy::setPlayerLocation(std::shared_ptr<sf::Vector2f> playerPos)
{
    _playerPos = playerPos;
}

std::list<Enemy::missilePtr> Enemy::getProjectiles()
{
    return _missiles;
}

sf::Vector2f Enemy::directionToPlayer()
{
    auto directionX = 0.f;
    auto currPosition = pirhana->getPosition();
    if(currPosition.x - _playerPos->x > _bounds->width/2)
        directionX = _playerPos->x + _bounds->width - currPosition.x;
    else if(_playerPos->x - currPosition.x > _bounds->width /2)
        directionX = _playerPos->x - _bounds->width - currPosition.x;
    else
        directionX = _playerPos->x - currPosition.x;
    
    auto directionY = _playerPos->y - currPosition.y;
    auto direction = sf::Vector2f(directionX,directionY);
    direction = direction/sqrt((direction.x*direction.x + direction.y*direction.y));
    return direction;
}

void Enemy::killEntity()
{
    _isDying = true;
    _hitbox.scale(0.f,0.f);
    for(auto iter : _gameObjects){
        iter->scale(0.f,0.f);
    }
    if(_missiles.size() == 0){
        setDead();
    }
}
