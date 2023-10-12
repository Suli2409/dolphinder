#ifndef PROJECTILE_H
#define PROJECTILE_H
#include <SFML/Graphics.hpp>
#include "Entity.h"
#include "GameObject.h"
#include <math.h>

class Projectile : public Entity
{
public:
    Projectile(){}
    /// @brief Constructor for the Laser class with additional parameters.
    /// @param initialVelocity The initial velocity vector of the projectile with which it will move for its lifetime.
    /// @param position The initial position
    Projectile(sf::Vector2f initialVelocity, sf::Vector2f position);

    
    /// @brief Constructor for the Laser class with additional parameters.
    /// @param initialVelocity The initial velocity vector of the projectile with which it will move for its lifetime.
    /// @param position The initial position
    /// @param type The GameObject::Type of the projectile.
    /// @param lifetime The time in seconds for which the projectile will exist
    /// @param dimensions
    /// @param hitboxDimensions
    Projectile(sf::Vector2f initialVelocity, sf::Vector2f position, GameObject::Type type, float lifetime, sf::Vector2f dimensions, sf::Vector2f hitboxDimensions = sf::Vector2f(5.f,5.f));
    virtual void update(sf::Time dt) override;
    ~Projectile(){}
private:
    gameObjPtr _laser;
    virtual void move(const sf::Vector2f &movement) override;
    void alignLaser();
    sf::Clock _life;
    sf::Time _lifetime = sf::seconds(0.5f);
    sf::Vector2f _laserDimensions = sf::Vector2f(1.f,1.f);
    sf::Vector2f _hitboxDimensions = sf::Vector2f(50.f,50.f);
};

#endif

/// @class Projectile
/// @brief An Entity object which has a time-based existence, and moves along with its initial velocity constantly. Generaliseable to any bullet/explosive/missile type