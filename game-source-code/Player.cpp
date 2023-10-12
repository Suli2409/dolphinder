#include "Player.h"

Player::Player(float speed, float damping, float size, float verticalRatio, sf::Vector2f origin) : movementSpeed{speed}, movementDamping{damping}, verticalSpeedRatio{verticalRatio}
{
    player->setScale(_playerDimensions);
    player->setOrigin(player->getScale()/2.f);
    player->setPosition(origin.x,origin.y);
    player->setScale(-size,size);
    gun->setScale(_playerDimensions);
    gun->setOrigin(gun->getScale()/2.f);
    gun->setPosition(player->getPosition().x,player->getPosition().y);
    gun->setScale(-size,size);
    shield->setScale(_playerDimensions);
    shield->setOrigin(shield->getScale()/2.f);
    shield->setPosition(player->getPosition().x,player->getPosition().y);
    shield->setScale(-size,size);

    _gameObjects.push_back(player);
    _gameObjects.push_back(gun);

    _hitbox.setSize(_hitboxSize);
    _hitbox.setOrigin(_hitboxOffset);
    _hitbox.setScale(-size,size);
    _hitbox.setPosition(sf::Vector2f(origin.x,origin.y));
}

void Player::update(sf::Time dt)
{   
        lasers.erase(std::remove_if(lasers.begin(),lasers.end(),
        [](laserPtr laser)
        {
            auto dead = !(laser->getAlive());
            if(dead){
                laser.reset();
            }
            return dead; 
        }
        ), lasers.end());

    if(_bounds != nullptr){
        checkBounds();
        wrapAround();
    }
    if(getAlive()){
        move(handleMovement(dt));
        handleAiming();
        spawnLaser();
    }
    
    for(auto iter : lasers)
    {
        iter->update(dt);
    }

    handleShield();
}

void Player::move(const sf::Vector2f &movement)
{
    player->move(movement);
    gun->move(movement);
    _hitbox.move(movement);
    shield->move(movement);
}

sf::Vector2f Player::handleMovement(sf::Time dt)
{
    _velocity *= movementDamping;

    if(_oxygenLevel <= 0.f){
        _velocity = sf::Vector2(0.f,10.f);
        auto movement = _velocity * _fallingSpeed * dt.asSeconds();
        return movement;
    }

    auto moveFactor = 1.0f;

    if((movingUp || movingDown) && (movingRight || movingLeft)){
        moveFactor = 1.0f / static_cast<float>(sqrt(2));
    }

    if (movingUp)
        _velocity.y -= moveFactor * verticalSpeedRatio;
    if (movingDown)
        _velocity.y += moveFactor * verticalSpeedRatio;
    if (movingRight)
        _velocity.x += moveFactor;
    if (movingLeft)
        _velocity.x -= moveFactor;

    if(movingUp || movingDown || movingLeft || movingRight){
        _oxygenLevel -= _oxygenDepletion * dt.asSeconds(); 
    }
    alignPlayer();

    auto movement = _velocity * movementSpeed * dt.asSeconds();
    return movement;
}

void Player::handleAiming()
{
    if(aimingRight)
        gun->setScale(abs(gun->getScale().x) * -1 ,gun->getScale().y);
    else
        gun->setScale(abs(gun->getScale().x) ,gun->getScale().y);

    
}

void Player::alignPlayer()
{
    player->setRotation(atan2(_velocity.y,_velocity.x) * 180 / M_PI);
    _hitbox.setRotation(player->getRotation());

    if(player->getRotation() > 90 && player->getRotation() < 270){
        player->setScale((player->getScale().x) ,abs(player->getScale().y) * -1);
        _hitbox.setScale((_hitbox.getScale().x) ,abs(_hitbox.getScale().y) * -1);
    }else{
        player->setScale((player->getScale().x) ,abs(player->getScale().y));
        _hitbox.setScale((_hitbox.getScale().x) ,abs(_hitbox.getScale().y));
    }
}


void Player::movePlayer(Direction direction, bool isMoving)
{
    switch (direction)
    {
    case Direction::Up:
        movingUp = isMoving;
        break;
     case Direction::Left:
        movingLeft = isMoving;
        break;
     case Direction::Down:
        movingDown = isMoving;
        break;
     case Direction::Right:
        movingRight = isMoving;
        break;
    default:
        break;
    }
}

void Player::aimPlayer(bool right, bool left)
{
    if(right || left)
        aimingRight = right || !(left);
}

void Player::spawnLaser()
{
    if(_cooldownTimer.getElapsedTime() >= _laserCooldown && isFiring){
        lasers.push_back(std::make_shared<Projectile>(Projectile(sf::Vector2f{_laserSpeed *(aimingRight ? 1 : -1) + _velocity.x * movementSpeed, 0.f}, player->getPosition(), GameObject::Type::Laser ,_laserLifetime.asSeconds(), _laserDimensions, _laserHitbox)));
        lasers.back()->setBounds(*_bounds);
        _cooldownTimer.restart();
    }
}

void Player::fireLaser(bool firing)
{
    isFiring = firing;
}

sf::Vector2f Player::getPos()
{
    return player->getPosition();
}

sf::FloatRect Player::getHitbox() const
{
    if(_shieldActive)
        return sf::FloatRect();
    return _hitbox.getGlobalBounds();
}

void Player::checkBounds(){
    auto playerBounds = _hitbox.getGlobalBounds();
    auto boundsOffset = playerBounds.getSize().y/2;
    auto boundSize = _bounds->height;
    auto playerHeight = playerBounds.height;
    if(player->getPosition().y <= (_bounds->top + boundsOffset)){
        _velocity = sf::Vector2f(_velocity.x,-_velocity.y);
        move(sf::Vector2f(0.f,(_bounds->top + boundsOffset) - playerBounds.top));
    }
     else if(player->getPosition().y >= (_bounds->top + boundSize - boundsOffset)){
        if(_oxygenLevel <= 0.f){
            killEntity();
        }
        _velocity = sf::Vector2f(_velocity.x,-_velocity.y);
        move(sf::Vector2f(0.f,((_bounds->top + boundSize - boundsOffset) - (playerBounds.top + boundsOffset))));
    }
}

std::list<Player::laserPtr>& Player::getLasers()
{
    return lasers;
}

std::vector<Entity::gameObjPtr>& Player::getObjects()
{
    _gameObjectsLasers = _gameObjects;
    for(auto laserIter : lasers){
        _gameObjectsLasers.push_back(laserIter->getObjects().back());
    }
    if(_shieldActive)
        _gameObjectsLasers.push_back(shield);
    return _gameObjectsLasers;
}

void Player::activateShield()
{
    if(_shieldCount > 0 && !_shieldActive){
        _shieldActive = true;
        _shieldTimer.restart();
    }
}

void Player::handleShield()
{
    if(_shieldTimer.getElapsedTime() >= _shieldLifespan && _shieldActive){
        _shieldActive = false;
        _shieldCount--;
    }
}

int Player::getShieldCount()
{
    return _shieldCount;
}

float Player::getShieldRemaining()
{
    if(_shieldActive){
        auto timeRatio = 1.f - _shieldTimer.getElapsedTime().asSeconds() / _shieldLifespan.asSeconds();
        return timeRatio;
    }
    return 1.f;
}

void Player::refillOxygen()
{
    _oxygenLevel = _maxOxygenLevel;
}

float Player::getOxygenRemaining()
{
    return _oxygenLevel/_maxOxygenLevel;
}