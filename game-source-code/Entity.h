#ifndef ENTITY_H
#define ENTITY_H
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "GameObject.h"

class Entity
{
public:
    typedef std::shared_ptr<GameObject> gameObjPtr;
    virtual void update(sf::Time dt) = 0;
    virtual sf::FloatRect getHitbox() const = 0;
    virtual bool checkCollision(sf::FloatRect targetHitbox) = 0;
    void setBounds(sf::FloatRect& currBounds){ bounds = &currBounds; }
    virtual std::vector<gameObjPtr>& getObjects() { return _gameObjects; }
    virtual void killEntity() { _isDying = true; _isAlive = false; }
    virtual void setDead() { _isAlive = false; }
    bool getAlive() { return _isAlive; }
    virtual ~Entity(){};
protected:
    std::vector<gameObjPtr> _gameObjects;
    sf::RectangleShape hitbox;
    sf::Vector2f _velocity;
    sf::FloatRect* bounds = nullptr;
    bool _isDying = false;
private:
    virtual void move(const sf::Vector2f &movement) = 0;
    bool _isAlive = true;
    virtual void wrapAround() = 0;
};
#endif