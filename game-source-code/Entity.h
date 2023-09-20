#ifndef ENTITY_H
#define ENTITY_H
#include <SFML/Graphics.hpp>
#include <vector>
#include "GameObject.h"

class Entity
{
public:
    virtual void drawEnt(sf::RenderTarget& target, sf::RenderStates states) const = 0;
    virtual void update(sf::Time dt) = 0;
    virtual sf::FloatRect getHitbox() const = 0;
    virtual bool checkCollision(sf::FloatRect targetHitbox) = 0;
    void setBounds(sf::FloatRect& currBounds){ bounds = &currBounds; }
    std::vector<GameObject*>& getObjects() { return _gameObjects; }
    virtual ~Entity(){};
protected:
    std::vector<GameObject*> _gameObjects;
    sf::Texture entityTexture;
    sf::Sprite entitySprite;
    sf::RectangleShape hitbox;
    sf::Vector2f velocity;
    sf::FloatRect* bounds = nullptr;
private:
    virtual void move(const sf::Vector2f &movement) = 0;
};
#endif