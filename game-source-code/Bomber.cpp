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
}

sf::Vector2f Bomber::handleMovement(sf::Time dt)
{   
    _velocity = directionToPlayer();
    if(_player->getLasers().size() > 0){
        auto _laserPos = _player->getLasers().back()->getHitbox().getPosition();
        auto currPosition = _enemy->getPosition();
        auto directionX = _velocity.x;
        auto directionY = _laserPos.y - currPosition.y;
        auto direction = sf::Vector2f(directionX,directionY);
        _velocity = -direction/sqrt((direction.x*direction.x + direction.y*direction.y)) * 2.f;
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
    _childrenEntities.push_back(std::make_shared<Laser>(Laser(sf::Vector2f{0.f,0.f}, _enemy->getPosition(), GameObject::Type::Bomb, _bombLifetime, _bombDimensions, _bombHitbox)));
    _childrenEntities.back()->setBounds(*_bounds);
    _cooldownTimer.restart();
    }
}