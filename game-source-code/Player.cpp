#include "Player.h"
#include <math.h>

Player::Player(float speed, float damping, float size, float verticalRatio, sf::Vector2f origin) : movementSpeed{speed}, movementDamping{damping}, verticalSpeedRatio{verticalRatio}
{
    playerTexture.loadFromFile("resources/DolphinIdle.png");
    playerSprite.setTexture(playerTexture);
    gunTexture.loadFromFile("resources/Gun.png");
    gunSprite.setTexture(gunTexture);
    hitbox.setFillColor(sf::Color::Red);

    playerSprite.setOrigin(playerTexture.getSize().x/2,playerTexture.getSize().y/2);
    playerSprite.setPosition(origin.x,origin.y);

    gunSprite.setOrigin(gunTexture.getSize().x/2,gunTexture.getSize().y/2);
    gunSprite.setPosition(playerSprite.getPosition().x,playerSprite.getPosition().y);

    playerSprite.setScale(-size,size);
    gunSprite.setScale(-size,size);

    hitbox.setSize(hitboxSize);
    hitbox.setOrigin(hitboxOffset);
    hitbox.setScale(-size,size);
    hitbox.setPosition(sf::Vector2f(origin.x,origin.y));
}

void Player::update(sf::Time dt)
{
    if(bounds != nullptr)
        checkBounds();
    if(isAlive)
        move(handleMovement(dt));
}

void Player::move(const sf::Vector2f &movement)
{
    playerSprite.move(movement);
    gunSprite.move(movement);
    hitbox.move(movement);
}

sf::Vector2f Player::handleMovement(sf::Time dt)
{
    velocity *= movementDamping;

    auto moveFactor = 1.0f;
    
    auto rightAim = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right);
    auto leftAim = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left);

    if(rightAim || leftAim)
        aimingRight = rightAim || !(leftAim);

    if((movingUp || movingDown) && (movingRight || movingLeft)){
        moveFactor = 1.0f / static_cast<float>(sqrt(2));
    }

    if (movingUp)
        velocity.y -= moveFactor * verticalSpeedRatio;
    if (movingDown)
        velocity.y += moveFactor * verticalSpeedRatio;
    if (movingRight)
        velocity.x += moveFactor;
    if (movingLeft)
        velocity.x -= moveFactor;

    playerSprite.setRotation(atan2(velocity.y,velocity.x) * 180 / M_PI);
    hitbox.setRotation(playerSprite.getRotation());

    if(playerSprite.getRotation() > 90 && playerSprite.getRotation() < 270){
        playerSprite.setScale((playerSprite.getScale().x) ,abs(playerSprite.getScale().y) * -1);
        hitbox.setScale((hitbox.getScale().x) ,abs(hitbox.getScale().y) * -1);
    }else{
        playerSprite.setScale((playerSprite.getScale().x) ,abs(playerSprite.getScale().y));
        hitbox.setScale((hitbox.getScale().x) ,abs(hitbox.getScale().y));
    }

    if(aimingRight)
        gunSprite.setScale(abs(gunSprite.getScale().x) * -1 ,gunSprite.getScale().y);
    else
        gunSprite.setScale(abs(gunSprite.getScale().x) ,gunSprite.getScale().y);

    auto movement = velocity * movementSpeed * dt.asSeconds();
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

bool Player::getAlive() { return isAlive; }

sf::FloatRect Player::getHitbox() const
{
    return hitbox.getGlobalBounds();
}

bool Player::checkCollision(sf::FloatRect targetHitbox)
{
    return targetHitbox.intersects(hitbox.getGlobalBounds());
}

void Player::drawEnt(sf::RenderTarget& target, sf::RenderStates states) const
{   
    //target.draw(hitbox,states); //Draw hitbox area
    target.draw(gunSprite,states);
    target.draw(playerSprite,states);
}

void Player::enemyContact()
{
    isAlive = false;
        playerSprite.setColor(sf::Color::Red);
}

//TODO: World wrap-around for left and right boundaries
void Player::checkBounds(){
    auto playerBounds = gunSprite.getGlobalBounds();
    auto boundsOffset = playerBounds.getSize().y/2;
    auto boundSize = bounds->height;
    auto playerHeight = playerBounds.height;
    if(playerBounds.top <= (bounds->top + boundsOffset)){
        velocity = sf::Vector2f(velocity.x,-velocity.y);
        move(sf::Vector2f(0.f,(bounds->top + boundsOffset) - playerBounds.top));
    }
     else if(playerBounds.top + playerHeight >= (bounds->top + boundSize - boundsOffset)){
        velocity = sf::Vector2f(velocity.x,-velocity.y);
        move(sf::Vector2f(0.f,((bounds->top + boundSize - boundsOffset) - (playerBounds.top + playerHeight))));
    }
}