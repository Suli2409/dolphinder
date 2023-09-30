#include "Enemy.h"

Enemy::Enemy(EnemyType enemy) : _enemyType(enemy)
{

}

void Enemy::checkBounds(){
    auto entityBounds = _hitbox.getGlobalBounds();
    auto boundsOffset = entityBounds.getSize().y*2.f;
    auto boundSize = _bounds->height;
    auto entityHeight = entityBounds.height;
    if(_enemy->getPosition().y <= (_bounds->top + boundsOffset)){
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
    _enemy->move(movement);
    _hitbox.move(movement);
}

std::vector<Entity::gameObjPtr>& Enemy::getObjects()
{
    _allGameObjects = _gameObjects;
    for(auto child : _childrenEntities){
        for(auto objIter : child->getObjects()){
            _allGameObjects.push_back(objIter);
        }
    }
    return _allGameObjects;
}

void Enemy::setPlayerLocation(std::shared_ptr<sf::Vector2f> playerPos)
{
    _playerPos = playerPos;
}

std::list<Enemy::entityPtr> Enemy::getChildren()
{
    return _childrenEntities;
}

sf::Vector2f Enemy::directionToPlayer()
{
    auto directionX = 0.f;
    auto currPosition = _enemy->getPosition();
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

void Enemy::alignEnemy()
{
    _enemy->setRotation(atan2(_velocity.y,_velocity.x) * 180 / M_PI);
    if(_enemy->getRotation() > 90 && _enemy->getRotation() < 270){
        _enemy->setScale((_enemy->getScale().x),abs(_enemy->getScale().y)* -1);
    }else{
        _enemy->setScale((_enemy->getScale().x),abs(_enemy->getScale().y));
    }
}

void Enemy::killEntity()
{
    _isDying = true;
    _hitbox.scale(0.f,0.f);
    for(auto iter : _gameObjects){
        iter->scale(0.f,0.f);
    }
    if(_childrenEntities.size() == 0){
        setDead();
    }
}

std::shared_ptr<sf::Vector2f> Enemy::getPlayerLocation()
{
    return _playerPos;
}

Enemy::EnemyType Enemy::getEnemyType() const
{
    return _enemyType;
}
