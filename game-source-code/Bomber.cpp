#include "Bomber.h"

Bomber::Bomber(sf::Vector2f position, std::shared_ptr<Player> player) : Enemy(EnemyType::Bomber), _player(player)
{   
    _enemy = std::make_shared<GameObject>(GameObject(GameObject::Type::Bomber));
    _gameObjects.push_back(_enemy);
    _enemy->setOrigin(_enemy->getScale()/2.f);
    _enemy->setPosition(position);
    _enemy->setScale(-size,size);

    _hitbox.setSize(_dimensions);
    _hitbox.setOrigin(_hitbox.getSize().x/2,_hitbox.getSize().y/2);
    _hitbox.setPosition(_enemy->getPosition());
    _hitbox.setScale(size,size);
    
    _velocity.x = 1.f;
    _horizontalDirection = 1.f;
}

sf::Vector2f Bomber::handleMovement(sf::Time dt)
{   
    _velocity = sf::Vector2f(_horizontalDirection ,sin(_oscillatingTimer*_oscillatingFrequency) + (0 -_enemy->getPosition().y)  * _returnToCentreSpeed /_bounds->height);
    _oscillatingTimer += dt.asSeconds();
    if(_player->getLasers().size() > 0){
        auto laserPos = _player->getLasers().back()->getHitbox().getPosition();
        auto currPosition = _enemy->getPosition();
        auto directionX = _velocity.x;
        auto directionY = laserPos.y - currPosition.y;
        auto direction = sf::Vector2f(directionX,directionY);
        if(abs(laserPos.x - currPosition.x) < _avoidanceDistance){
            _velocity = -direction/sqrt((direction.x*direction.x + direction.y*direction.y)) * _avoidanceSpeed;
            _horizontalDirection = -_horizontalDirection;
        }
    }
    alignEnemy();
    auto movement = _velocity * movementSpeed * dt.asSeconds();
    return movement;
}

void Bomber::update(sf::Time dt)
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
        dropBomb();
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

void Bomber::move(const sf::Vector2f &movement)
{
    _enemy->move(movement);
    _hitbox.move(movement);
}

void Bomber::dropBomb()
{   
    if(_cooldownTimer.getElapsedTime() >= _bombCooldown){
    _childrenEntities.push_back(std::make_shared<Projectile>(Projectile(sf::Vector2f{0.f,0.f}, _enemy->getPosition(), GameObject::Type::Bomb, _bombLifetime, _bombDimensions, _bombHitbox)));
    _childrenEntities.back()->setBounds(*_bounds);
    _cooldownTimer.restart();
    }
}