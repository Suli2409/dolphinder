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
    /// @brief Shared Pointer to dynamically allocated GameObject
    typedef std::shared_ptr<GameObject> gameObjPtr;
    /// @brief Shared Pointer to dynamically allocated Entity
    typedef std::shared_ptr<Entity> entityPtr;

    virtual ~Entity(){};
    virtual void update(sf::Time dt) = 0;

    /// @brief Returns the hitbox of the Entity
    /// @details Can be used in conjunction with Entity::checkCollision() to test collision interactions between entities
    /// @return sf::FloatRect hitbox as defined by the individual entity type.
    virtual sf::FloatRect getHitbox() const;

    /// @brief Checks intersection of hitboxes
    /// @param targetHitbox 
    /// @return True if hitboxes intersect, false if not
    virtual bool checkCollision(sf::FloatRect targetHitbox);

    /// @brief Get all GameObject objects related to the Entity
    /// @details Allows access to Entity transformation/type information while masking other entity information.
    /// @return 
    virtual std::vector<gameObjPtr>& getObjects();

    /// @brief Sets an Entity status to _isDying
    /// @details  Allows the Entity to handle death behaviour and remaining children before being flagged as dead
    virtual void killEntity();

    /// @brief Set the boundaries for the Entity
    /// @param currBounds 
    void setBounds(sf::FloatRect& currBounds);
    bool getAlive();

protected:
    /// @brief Wrap around Entity to opposite horizontal boundary.
    void wrapAround();
    /// @brief Immediately set Entity as dead
    /// @details Used internally by Entity types to handle specific death behaviour
    void setDead();

    /// @brief A vector of all GameObjects making up the representation of an Entity
    std::vector<gameObjPtr> _gameObjects;
    /// @brief The bounds of which an Entity collides with another Entity
    sf::RectangleShape _hitbox;
    /// @brief Stored velocity with which the Entity will move
    sf::Vector2f _velocity;
    std::shared_ptr<sf::FloatRect> _bounds =  std::make_shared<sf::FloatRect>(sf::FloatRect{-FLT_MAX/2,-FLT_MAX/2,FLT_MAX,FLT_MAX});
    /// @brief Flag for Entity which is not active but has children that are still persisting
    bool _isDying = false;
    
private:
    virtual void move(const sf::Vector2f &movement) = 0;
    bool _isAlive = true;
};
#endif

/// @class Entity
/// @brief An Object in the game world that generally moves, has an alive status, and a hitbox with collision checking.