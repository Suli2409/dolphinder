#ifndef ENTITYHANDLER_H
#define ENTITYHANDLER_H
#include <list>
#include <memory>
#include "Entity.h"
#include "Player.h"

class EntityHandler
{ 
public:
    typedef std::shared_ptr<Entity> entityPtr;
    typedef std::shared_ptr<Player> playerPtr;
    EntityHandler(){};
    bool addEntity(entityPtr entity);
    bool addPlayer(playerPtr currPlayer);
    void update(sf::Time dt = sf::seconds(1.0f));
    void setBounds(sf::FloatRect currBounds);
    Player& getPlayer();
    std::list<entityPtr>& getEntities();
private:
    std::list<entityPtr> entities;
    std::shared_ptr<sf::FloatRect> bounds = nullptr;
    playerPtr player = nullptr;

    void removeDeadEntities();
};
#endif