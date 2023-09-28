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

    virtual ~Entity(){};

    virtual void update(sf::Time dt) = 0;
    virtual sf::FloatRect getHitbox() const;
    virtual bool checkCollision(sf::FloatRect targetHitbox);
    virtual std::vector<gameObjPtr>& getObjects() { return _gameObjects; }
    virtual void killEntity();

    void setBounds(sf::FloatRect& currBounds);
    bool getAlive();

protected:
    void wrapAround();
    void setDead();

    std::vector<gameObjPtr> _gameObjects;
    sf::RectangleShape _hitbox;
    sf::Vector2f _velocity;
    sf::FloatRect* _bounds = nullptr;
    bool _isDying = false;
    
private:
    virtual void move(const sf::Vector2f &movement) = 0;
    bool _isAlive = true;
};
#endif