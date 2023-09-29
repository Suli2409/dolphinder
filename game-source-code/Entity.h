#ifndef ENTITY_H
#define ENTITY_H
#include <SFML/Graphics.hpp>
#include <vector>
#include <float.h>
#include <memory>
#include "GameObject.h"

class Entity
{
public:
    typedef std::shared_ptr<GameObject> gameObjPtr;
    typedef std::shared_ptr<Entity> entityPtr;

    virtual ~Entity(){};
    virtual void update(sf::Time dt) = 0;
    virtual sf::FloatRect getHitbox() const;
    virtual bool checkCollision(sf::FloatRect targetHitbox);
    virtual std::vector<gameObjPtr>& getObjects();
    virtual void killEntity();

    void setBounds(sf::FloatRect& currBounds);
    bool getAlive();

protected:
    void wrapAround();
    void setDead();

    std::vector<gameObjPtr> _gameObjects;
    sf::RectangleShape _hitbox;
    sf::Vector2f _velocity;
    std::shared_ptr<sf::FloatRect> _bounds =  std::make_shared<sf::FloatRect>(sf::FloatRect{-FLT_MAX/2,-FLT_MAX/2,FLT_MAX,FLT_MAX});
    bool _isDying = false;
    
private:
    virtual void move(const sf::Vector2f &movement) = 0;
    bool _isAlive = true;
};
#endif