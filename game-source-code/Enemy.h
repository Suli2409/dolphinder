#ifndef ENEMY_H
#define ENEMY_H
#include <math.h>
#include <list>
#include "Entity.h"
#include "Projectile.h"

class Enemy : public Entity {
public:
    /// @enum EnemyType
    /// @brief The Species of Enemy
    enum struct EnemyType
    {
        Pirhana,
        Grouper,
        Guppy,
        Bomber
    };
    /// @brief Constructor for an Enemy, called explicity in derived class constructor in order to specify the EnemyType
    /// @param type 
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
    /// @brief The principle GameObject of the Enemy
    gameObjPtr _enemy;
    /// @brief List of pointers to dynamically allocated children entities
    std::list<entityPtr> _childrenEntities;
    /// @brief All GameObjects relevant to Enemy
    std::vector<gameObjPtr> _allGameObjects;

    /// @brief Returns a normalized Vector pointing in the direction of the Player with wrap-around taken into consideration
    sf::Vector2f directionToPlayer();
    /// @brief Returns a Vector to the current Player location
    std::shared_ptr<sf::Vector2f> getPlayerLocation();
    /// @brief Check if the Enemy is at the boundaries and prevent crossing of the boundaries
    void checkBounds();
    /// @brief Rotates an Enemy aligning it to the direction of its velocity
    void alignEnemy();
private:
    virtual void move(const sf::Vector2f &movement) override;
    virtual sf::Vector2f handleMovement(sf::Time dt) = 0;
    std::shared_ptr<sf::Vector2f> _playerPos = std::make_shared<sf::Vector2f>(sf::Vector2f(0,0));
    EnemyType _enemyType = EnemyType::Pirhana;
};
#endif

/// @class Enemy
/// @brief Entities specifically with knowledge of Player position, basic AI, and child entities.