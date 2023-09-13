#include "Enemy.h"

Enemy::Enemy()
{
    entityTexture.loadFromFile("resources/Enemy.png");
    entitySprite.setTexture(entityTexture);
    entitySprite.setOrigin(entityTexture.getSize().x/2,entityTexture.getSize().y/2);
    entitySprite.setScale(-2.5f,2.5f);
    entitySprite.setPosition(600 + rand() % 400, 350 + rand() % 200);
}

Enemy::Enemy(const Enemy &e)
{
    entitySprite = e.entitySprite;
    entityTexture.loadFromFile("resources/Enemy.png");
    entitySprite.setTexture(entityTexture);
}

void Enemy::drawEnt(sf::RenderTarget& target, sf::RenderStates states) const
{
    target.draw(entitySprite, states);
}

sf::Vector2f Enemy::handleMovement(sf::Time dt)
{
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

void Enemy::checkBounds(){
    auto entityBounds = entitySprite.getGlobalBounds();
    auto boundsOffset = entityBounds.getSize().y*2;
    auto bounds = view->getViewport();
    auto boundSize = view->getSize().y;
    auto entityHeight = entityBounds.height;
    if(entityBounds.top <= (boundsOffset)){
        velocity = sf::Vector2f(velocity.x,-velocity.y);
        move(sf::Vector2f(0.f,(boundsOffset) - entityBounds.top));
    }
     else if(entityBounds.top + entityHeight >= (bounds.top + bounds.height)*boundSize){
        velocity = sf::Vector2f(velocity.x,-velocity.y);
        move(sf::Vector2f(0.f,((bounds.top + bounds.height)*boundSize - (entityBounds.top + entityHeight))));
    }
}

void Enemy::move(const sf::Vector2f &movement)
{
    entitySprite.move(movement);
}
