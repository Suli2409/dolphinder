#include "Pirhana.h"

Pirhana::Pirhana(sf::Vector2f position) : Enemy(EnemyType::Pirhana)
{   
    _enemy = std::make_shared<GameObject>(GameObject(GameObject::Type::Pirhana));
    _gameObjects.push_back(_enemy);
    _enemy->setOrigin(_enemy->getScale()/2.f);
    _enemy->setPosition(position);
    _enemy->setScale(-size,size);

    _hitbox.setSize(_dimensions);
    _hitbox.setOrigin(_hitbox.getSize().x/2,_hitbox.getSize().y/2);
    _hitbox.setPosition(_enemy->getPosition());
    _hitbox.setScale(size,size);
}

sf::Vector2f Pirhana::handleMovement(sf::Time dt)
{   
    //Move towards player
    if(_status == Status::Neutral || _status == Status::Mutated){
        _velocity = directionToPlayer();
    }
    alignEnemy();
    auto movement = _velocity * movementSpeed * dt.asSeconds();
    return movement;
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
        if(_status == Status::Neutral || _status == Status::Mutated){
            fireMissile();
        }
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
    _childrenEntities.push_back(std::make_shared<Projectile>(Projectile(missileDirection * _missileSpeed, _enemy->getPosition(), GameObject::Type::Missile, _missileLifetime, _missileDimensions, _missileHitbox)));
    _childrenEntities.back()->setBounds(*_bounds);
    _cooldownTimer.restart();
    }
}

void Pirhana::move(const sf::Vector2f &movement)
{
    _enemy->move(movement);
    _hitbox.move(movement);
}

bool Pirhana::captureTarget(std::shared_ptr<sf::Vector2f> target)
{
    auto directionX = 0.f;
    auto currPosition = _enemy->getPosition();
    if(currPosition.x - target->x > _bounds->width/2)
        directionX = target->x + _bounds->width - currPosition.x;
    else if(target->x - currPosition.x > _bounds->width /2)
        directionX = target->x - _bounds->width - currPosition.x;
    else
        directionX = target->x - currPosition.x;
    
    auto directionY = target->y - currPosition.y;
    auto direction = sf::Vector2f(directionX,directionY);
    auto distance = sqrt((direction.x*direction.x + direction.y*direction.y));
    if(distance > 5.f && _status != Status::Capturing){
        _status = Status::Targeting;
        movementSpeed = _targetingSpeed;
        _velocity = direction/distance;
        return false;
    } else if(_status != Status::Mutated){
        _status = Status::Capturing;
        movementSpeed = _captureSpeed;
        _velocity.x = 0.f;
        _velocity.y = -1.f;
        if(_enemy->getPosition().y <= -_bounds->height/2.f + 100){
            _status = Status::Mutated;
            //TODO: make const float for each states
            movementSpeed = _mutatedSpeed;
            _enemy->scale(2.5f,2.5f);
            _hitbox.scale(2.5f,2.5f);
            _missileCooldown = sf::seconds(0.3f);
            _missileSpeed = 800.f;
        }
    }
    return true;
}

Pirhana::Status Pirhana::getStatus() const
{
    return _status;
}

void Pirhana::killEntity()
{
    _isDying = true;
    _hitbox.scale(0.f,0.f);
    for(auto iter : _gameObjects){
        iter->scale(0.f,0.f);
    }
    if(_childrenEntities.size() == 0){
        setDead();
    }
    _status = Status::Neutral;
}

void Pirhana::setStatusNeutral()
{
    _status = Status::Neutral;
}