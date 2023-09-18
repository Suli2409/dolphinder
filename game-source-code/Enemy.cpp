#include "Enemy.h"

Enemy::Enemy()
{
    entityTexture.loadFromFile("resources/Enemy.png");
    entitySprite.setTexture(entityTexture);
    entitySprite.setOrigin(entityTexture.getSize().x/2,entityTexture.getSize().y/2);
    entitySprite.setScale(-size,size);
    entitySprite.setPosition(rand() % 5000 - 2500, rand() % 1500 - 750);

    hitbox.setFillColor(sf::Color::Red);
    hitbox.setSize(entitySprite.getGlobalBounds().getSize()/2.f);
    hitbox.setOrigin(hitbox.getSize().x/2,hitbox.getSize().y/2);
    hitbox.setPosition(entitySprite.getPosition());
}

Enemy::Enemy(const Enemy &e)
{   
    //TODO: Make texture loading Context base to stop unnecessary loads
    entitySprite = e.entitySprite;
    entityTexture.loadFromFile("resources/Enemy.png");
    entitySprite.setTexture(entityTexture);

    hitbox = e.hitbox;
}

void Enemy::drawEnt(sf::RenderTarget& target, sf::RenderStates states) const
{
    //target.draw(hitbox,states); //Draw hitbox area
    target.draw(entitySprite, states);
}

sf::Vector2f Enemy::handleMovement(sf::Time dt)
{   
    //(unseeded) Random walk - demonstrative purposes
    velocity.x += rand() % 3 + (-1);
    velocity.y += rand() % 3 + (-1);

    entitySprite.setRotation(atan2(velocity.y,velocity.x) * 180 / M_PI);
    if(entitySprite.getRotation() > 90 && entitySprite.getRotation() < 270){
        entitySprite.setScale((entitySprite.getScale().x),abs(entitySprite.getScale().y)* -1);
    }else{
        entitySprite.setScale((entitySprite.getScale().x),abs(entitySprite.getScale().y));
    }
    auto movement = velocity * movementSpeed * dt.asSeconds();
    return movement;
}

void Enemy::update(sf::Time dt)
{
    checkBounds();
    move(handleMovement(dt));
}

sf::FloatRect Enemy::getHitbox() const
{
    return hitbox.getGlobalBounds();
}

bool Enemy::checkCollision(sf::FloatRect targetHitbox)
{
    return targetHitbox.intersects(hitbox.getGlobalBounds());
}

void Enemy::checkBounds(){
    auto entityBounds = entitySprite.getGlobalBounds();
    auto boundsOffset = entityBounds.getSize().y/2;
    auto boundSize = bounds->height;
    auto entityHeight = entityBounds.height;
    if(entityBounds.top <= (bounds->top + boundsOffset)){
        velocity = sf::Vector2f(velocity.x,-velocity.y);
        move(sf::Vector2f(0.f,(bounds->top + boundsOffset) - entityBounds.top));
    }
     else if(entityBounds.top + entityHeight >= (bounds->top + boundSize - boundsOffset)){
        velocity = sf::Vector2f(velocity.x,-velocity.y);
        move(sf::Vector2f(0.f,((bounds->top + boundSize - boundsOffset) - (entityBounds.top + entityHeight))));
    }
}

void Enemy::move(const sf::Vector2f &movement)
{
    entitySprite.move(movement);
    hitbox.move(movement);
}
