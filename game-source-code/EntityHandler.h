#ifndef ENTITYHANDLER_H
#define ENTITYHANDLER_H
#include <list>
#include <memory>
#include "Entity.h"
#include "Enemy.h"
#include "Player.h"

class EntityHandler
{ 
public:
    typedef std::shared_ptr<Enemy> enemyPtr;
    typedef std::shared_ptr<Player> playerPtr;
    EntityHandler(){};
    bool addEnemy(enemyPtr entity);
    bool addPlayer(playerPtr currPlayer);
    void update(sf::Time dt = sf::seconds(1.0f));
    void setBounds(sf::FloatRect currBounds);
    Player& getPlayer();
    std::list<enemyPtr>& getEntities();
private:
    std::list<enemyPtr> enemies;
    std::shared_ptr<sf::FloatRect> bounds = nullptr;
    playerPtr player = nullptr;
    std::shared_ptr<sf::Vector2f> _playerPos = std::make_shared<sf::Vector2f>(sf::Vector2f(0.f,0.f));
    void removeDeadEntities();
};
#endif