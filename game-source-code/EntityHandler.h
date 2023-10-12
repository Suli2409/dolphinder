#ifndef ENTITYHANDLER_H
#define ENTITYHANDLER_H
#include <list>
#include <memory>
#include <map>
#include <algorithm>
#include <random>
#include "Entity.h"
#include "Pirhana.h"
#include "Grouper.h"
#include "Bomber.h"
#include "Player.h"
#include "Oxygen.h"
#include "Diver.h"

class EntityHandler
{ 
public:
    /// @brief Shared Pointer to a dynamically allocated Enemy
    typedef std::shared_ptr<Enemy> enemyPtr;
    /// @brief Shared Pointer to a dynamically allocated Player object
    typedef std::shared_ptr<Player> playerPtr;
    /// @brief Shared Pointer to a dynamically allocated Oxygen object
    typedef std::shared_ptr<Oxygen> oxygenPtr;
    /// @brief Shared Pointer to a dynamically allocated Diver object
    typedef std::shared_ptr<Diver> humanoidPtr;
    /// @brief Shared Pointer to a dynamically allocated Entity
    typedef std::shared_ptr<Entity> entityPtr;
    EntityHandler();
    void update(sf::Time dt = sf::seconds(1.0f));

    /// @brief Set the boundaries enforced on all Entity objects
    /// @param bounds 
    void setBounds(sf::FloatRect bounds);

    /// @brief Main Player object
    Player& getPlayer();

    /// @brief Return a combined pointer list of all entity objects
    /// @return A list of entityPtr
    std::list<entityPtr>& getEntities();

    /// @brief Check if the total amount of Enemy objects have been spawned and subsequently killed
    /// @return True if total spawned and killed, false if enemies remaining
    bool checkEnemiesDepleted();

    /// @brief The score obtained from killing enemies
    int getScore() const;
private:
    std::list<enemyPtr> _enemies;
    std::list<oxygenPtr> _oxygens;
    std::list<humanoidPtr> _humanoids;
    std::list<entityPtr> _allEntities;

    const float horizontalScreenSize = 1600.f;
    const float verticalScreenSize = 900.f;
    const float horizontalBoundSize = 6400.f;
    const float _gameViewRatio = 0.8f;
    const float verticalBoundSize = verticalScreenSize * _gameViewRatio;
    std::shared_ptr<sf::FloatRect> _bounds = std::make_shared<sf::FloatRect>(sf::FloatRect{-horizontalBoundSize/2,-verticalBoundSize/2,horizontalBoundSize,verticalBoundSize});
    const float _playerSpeed = 100.f;
    const float _playerDamping = 0.9f;
    const float _verticalSpeedRatio = 0.5f;
    const float _playerSize = 2.f;
    playerPtr player = nullptr;
    
    std::shared_ptr<sf::Vector2f> _playerPos = std::make_shared<sf::Vector2f>(sf::Vector2f(0.f,0.f));
    void removeDeadEntities();

    std::random_device _seed;
    std::mt19937 _randomNumGen;
    std::uniform_int_distribution<int> _distX;
    std::uniform_int_distribution<int> _distY;
    std::uniform_int_distribution<int> _distEnem;
    sf::Vector2f getRandomPosition();
    bool spawnEnemyOfType(Enemy::EnemyType type);
    int enemyScore(Enemy::EnemyType type);
    enemyPtr enemyFactory(Enemy::EnemyType type);
    void spawnOxygen();
    void spawnHumanoid();
    void runSpawnCycle();
    void runAbductionCycle();
    bool addEnemy(enemyPtr entity);
    bool addPlayer(playerPtr currPlayer);
    bool addOxygen(oxygenPtr oxygen);
    bool addHumanoid(humanoidPtr humanoid);
    void updatePlayer(sf::Time dt);
    void updateEnemies(sf::Time dt);
    void updateOxygen(sf::Time dt);
    void updateHumanoids(sf::Time dt);

    sf::Clock _cooldownTimer;
    sf::Time _spawnCooldown = sf::seconds(1.0f);
    sf::Clock _oxygenSpawnTimer;
    sf::Time _oxygenSpawnCooldown = sf::seconds(5.0f);
    float _playerSafeRange = 500.f;

    const std::map<Enemy::EnemyType,int> _maxEnemyOfType = 
    {
        {Enemy::EnemyType::Pirhana, 7},
        {Enemy::EnemyType::Grouper, 1},
        {Enemy::EnemyType::Bomber, 2},
        {Enemy::EnemyType::Guppy, 0}
    };

    std::map<Enemy::EnemyType,int> _enemyCount = 
    {
        {Enemy::EnemyType::Pirhana, 0},
        {Enemy::EnemyType::Grouper, 0},
        {Enemy::EnemyType::Bomber, 0},
        {Enemy::EnemyType::Guppy, 0}
    };

    const std::map<Enemy::EnemyType,int> _enemyScore = 
    {
        {Enemy::EnemyType::Pirhana, 100},
        {Enemy::EnemyType::Grouper, 500},
        {Enemy::EnemyType::Bomber, 300},
        {Enemy::EnemyType::Guppy, 0}
    };
    int _totalEnemies = 50;
    int _totalEnemiesSpawned = 0;

    int _maxOxygen = 2;
    int _oxygenCount = 0;

    int _maxHumanoids = 4;
    int _humanoidCount = 0;
    const int _humanoidSaveScore = 500;
    const int _humanoidKillScore = -250;
    std::vector<std::shared_ptr<Pirhana>> _pirhanaList;
    sf::Clock _humanoidAbductionTimer;
    sf::Time _humanoidAbductionCooldown = sf::seconds(10.0f);

    int _score = 0;
};
#endif

/// @class EntityHandler
/// @brief Spawns, and handles all interactions of Entity(s)