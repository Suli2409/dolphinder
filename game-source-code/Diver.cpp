#include "Diver.h"

Diver::Diver(sf::Vector2f position)
{ 
    _diver = std::make_shared<GameObject>(GameObject(GameObject::Type::Diver));
    _gameObjects.push_back(_diver);
    _diver->setScale(-size,size);
    _diver->setOrigin(_diver->getScale()/2.f);
    _diver->setPosition(position.x,position.y - _bottomOffset);

    _hitbox.setSize(_dimensions);
    _hitbox.setOrigin(_hitbox.getSize().x/2,_hitbox.getSize().y/2 - _dimensions.y/2);
    _hitbox.setPosition(_diver->getPosition());
    _hitbox.setScale(size,size);
}

sf::Vector2f Diver::handleMovement(sf::Time dt)
{   
    if(_status == Status::Captured && _captor != nullptr){
        _velocity = _captor->getHitbox().getPosition() - _diver->getPosition();
    } else {
    }

    switch (_status)
    {
    case Status::Captured:
        if(_captor == nullptr || _captor->getStatus() != Pirhana::Status::Capturing){
            _status = Status::Falling;
        } else {
            _velocity = (_captor->getHitbox().getPosition() + _capturedPosition) - _diver->getPosition();
        }

        if(_captor != nullptr && _captor->getStatus() == Pirhana::Status::Mutated){
            killEntity();
        }
        break;
    case Status::Falling:
        if(_diver->getPosition().y > _bounds->height/2.f - _bottomOffset)
        {
            killEntity();
        }
        if(_savior->checkCollision(getHitbox()))
        {
            _status = Status::Saved;
        }
        _velocity.x = 0.f;
        _velocity.y = 1.f;
        break;
    case Status::Saved:
        if(_savior != nullptr){
            _velocity = (_savior->getObjects()[0]->getPosition() + _capturedPosition) - _diver->getPosition();
        }
        if(_diver->getPosition().y > _bounds->height/2.f - _bottomOffset)
        {
            _status = Status::Landed;
        }
        break;
    default:
        _velocity.x = 1.f;
        _velocity.y = 0.f;
        break;
    }
    auto movement = _velocity * movementSpeed * dt.asSeconds();
    return movement;
}

void Diver::update(sf::Time dt)
{
    if(!_isDying){
        move(handleMovement(dt));
    }
    wrapAround();
}

void Diver::move(const sf::Vector2f &movement)
{
    _diver->move(movement);
    _hitbox.move(movement);
}

bool Diver::confirmLanded()
{
    if(_status == Status::Landed){
        _status = Status::Neutral;
        return true;
    }
    return false;
}

std::shared_ptr<Pirhana>& Diver::getCaptor()
{
    return _captor;
}
std::shared_ptr<Player>& Diver::getSavior()
{
    return _savior;
}