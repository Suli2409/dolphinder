#include "Player.h"
#include <math.h>

Player::Player(float speed, float damping, float size, float verticalRatio, sf::Vector2f origin) : movementSpeed{speed}, movementDamping{damping}, verticalSpeedRatio{verticalRatio}
{
    playerTexture.loadFromFile("resources/DolphinIdle.png");
    playerSprite.setTexture(playerTexture);
    gunTexture.loadFromFile("resources/Gun.png");
    gunSprite.setTexture(gunTexture);

    playerSprite.setOrigin(playerTexture.getSize().x/2,playerTexture.getSize().y/2);
    playerSprite.setPosition(origin.x,origin.y);

    gunSprite.setOrigin(gunTexture.getSize().x/2,gunTexture.getSize().y/2);
    gunSprite.setPosition(playerSprite.getPosition().x,playerSprite.getPosition().y);

    playerSprite.setScale(-size,size);
    gunSprite.setScale(-size,size);
}

void Player::update(sf::Time dt)
{
    if(bounds != nullptr){
        checkBounds();
    }
    move(handleMovement(dt));
}

void Player::move(const sf::Vector2f &movement)
{
    playerSprite.move(movement);
    gunSprite.move(movement);
}

sf::Vector2f Player::handleMovement(sf::Time dt)
{
    movementVector *= movementDamping;

    auto moveFactor = 1.0f;
    
    auto rightAim = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right);
    auto leftAim = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left);

    if(rightAim || leftAim)
        aimingRight = rightAim || !(leftAim);

    if((movingUp || movingDown) && (movingRight || movingLeft)){
        moveFactor = 1.0f / static_cast<float>(sqrt(2));
    }

    if (movingUp)
        movementVector.y -= moveFactor * verticalSpeedRatio;
    if (movingDown)
        movementVector.y += moveFactor * verticalSpeedRatio;
    if (movingRight)
        movementVector.x += moveFactor;
    if (movingLeft)
        movementVector.x -= moveFactor;

    playerSprite.setRotation(atan2(movementVector.y,movementVector.x) * 180 / M_PI);

    if(playerSprite.getRotation() > 90 && playerSprite.getRotation() < 270){
        playerSprite.setScale((playerSprite.getScale().x) ,abs(playerSprite.getScale().y) * -1);
    }else{
        playerSprite.setScale((playerSprite.getScale().x) ,abs(playerSprite.getScale().y));
    }

    if(aimingRight)
        gunSprite.setScale(abs(gunSprite.getScale().x) * -1 ,gunSprite.getScale().y);
    else
        gunSprite.setScale(abs(gunSprite.getScale().x) ,gunSprite.getScale().y);

    auto movement = movementVector * movementSpeed * dt.asSeconds();
    return movement;
}

void Player::handleDirectionalInput(sf::Keyboard::Key key, bool keyState)
{
    switch (key)
    {
    case sf::Keyboard::W:
        movingUp = keyState;
        break;
     case sf::Keyboard::A:
        movingLeft = keyState;
        break;
     case sf::Keyboard::S:
        movingDown = keyState;
        break;
     case sf::Keyboard::D:
        movingRight = keyState;
        break;
    default:
        break;
    }
}

sf::Vector2f Player::getPos()
{
    return playerSprite.getPosition();
}

void Player::setBounds(sf::FloatRect& currBounds)
{
    bounds = &currBounds;
}

void Player::drawPlayer(sf::RenderWindow &window)
{  
    window.draw(gunSprite);
    window.draw(playerSprite);
}

//TODO: World wrap-around for left and right boundaries
void Player::checkBounds(){
    auto playerBounds = gunSprite.getGlobalBounds();
    auto boundsOffset = playerBounds.getSize().y/2;
    auto boundSize = bounds->height;
    auto playerHeight = playerBounds.height;
    if(playerBounds.top <= (bounds->top + boundsOffset)){
        movementVector = sf::Vector2f(movementVector.x,-movementVector.y);
        move(sf::Vector2f(0.f,(bounds->top + boundsOffset) - playerBounds.top));
    }
     else if(playerBounds.top + playerHeight >= (bounds->top + boundSize - boundsOffset)){
        movementVector = sf::Vector2f(movementVector.x,-movementVector.y);
        move(sf::Vector2f(0.f,((bounds->top + boundSize - boundsOffset) - (playerBounds.top + playerHeight))));
    }
}