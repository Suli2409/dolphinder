#ifndef ENTITYHANDLER_H
#define ENTITYHANDLER_H
#include <list>
#include <memory>
#include <random>
#include "Entity.h"
#include "Enemy.h"
#include "Player.h"

class EntityHandler
{ 
public:
    typedef std::shared_ptr<Enemy> enemyPtr;
    typedef std::shared_ptr<Player> playerPtr;
    EntityHandler();
    bool addEnemy(enemyPtr entity);
    bool addPlayer(playerPtr currPlayer);
    void update(sf::Time dt = sf::seconds(1.0f));
    void setBounds(sf::FloatRect currBounds);
    Player& getPlayer();
    std::list<enemyPtr>& getEntities();
    bool getAllEnemiesDead();
private:
    std::list<enemyPtr> enemies;
    std::shared_ptr<sf::FloatRect> _bounds = nullptr;
    playerPtr player = nullptr;
    std::shared_ptr<sf::Vector2f> _playerPos = std::make_shared<sf::Vector2f>(sf::Vector2f(0.f,0.f));
    void removeDeadEntities();

    std::random_device _seed;
    std::mt19937 _randomNumGen;
    std::uniform_int_distribution<int> _distX;
    std::uniform_int_distribution<int> _distY;
    sf::Vector2f getRandomPosition();
    void spawnPirhana();
    sf::Clock _cooldownTimer;
    sf::Time _spawnCooldown = sf::seconds(1.0f);
    float _playerSafeRange = 500.f;

    int _maxPirhanas = 18;
    int _totalEnemies = 30;
    int _totalEnemiesSpawned = 0;
    int _enemyCount = 0;
};
#endif