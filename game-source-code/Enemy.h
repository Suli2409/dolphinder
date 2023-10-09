#ifndef ENEMY_H
#define ENEMY_H
#include <math.h>
#include <list>
#include "Entity.h"
#include "Laser.h"

class Enemy : public Entity {
public:
    /// @enum EnemyType
    enum struct EnemyType
    {
        Pirhana,
        Grouper,
        Guppy,
        Bomber
    };
    Enemy(EnemyType type);
    virtual void update(sf::Time dt) = 0;
    virtual std::vector<gameObjPtr>& getObjects() override;
    virtual void killEntity() override;
    /// @brief Returns a list of pointers to all child Entity objects of the enemy
    std::list<entityPtr> getChildren();
    /// @brief Provide Player location data for AI behaviour
    /// @param playerPos 
    void setPlayerLocation(std::shared_ptr<sf::Vector2f> playerPos);
    /// @brief Get the type of enemy
    /// @return The specific EnemyType 
    EnemyType getEnemyType() const;
protected:
    gameObjPtr _enemy;
    std::list<entityPtr> _childrenEntities;
    std::vector<gameObjPtr> _allGameObjects;

    sf::Vector2f directionToPlayer();
    std::shared_ptr<sf::Vector2f> getPlayerLocation();
    void checkBounds();
    void alignEnemy();
private:
    virtual void move(const sf::Vector2f &movement) override;
    virtual sf::Vector2f handleMovement(sf::Time dt) = 0;
    std::shared_ptr<sf::Vector2f> _playerPos = std::make_shared<sf::Vector2f>(sf::Vector2f(0,0));
    EnemyType _enemyType = EnemyType::Pirhana;
};
#endif