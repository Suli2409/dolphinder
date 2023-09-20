#ifndef ENTITYHANDLER_H
#define ENTITYHANDLER_H
#include <vector>
#include <memory>
#include "Entity.h"
#include "Player.h"

class EntityHandler : public sf::Drawable
{ 
public:
    typedef std::shared_ptr<Entity> entityPtr;
    typedef std::shared_ptr<Player> playerPtr;
    EntityHandler(){};
    bool addEntity(entityPtr entity);
    bool addPlayer(playerPtr currPlayer);
    void update(sf::Time dt = sf::seconds(1.0f));
    void setBounds(sf::FloatRect& currBounds);
    Player& getPlayer();
    std::vector<entityPtr>& getEntities();
private:
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const;
    std::vector<entityPtr> entities;
    sf::FloatRect* bounds = nullptr;
    playerPtr player = nullptr;
};
#endif