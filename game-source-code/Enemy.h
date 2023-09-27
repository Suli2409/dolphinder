#ifndef ENEMY_H
#define ENEMY_H
#include <math.h>
#include <list>
#include "Entity.h"
#include "Laser.h"

class Enemy : public Entity {
public:
    Enemy(sf::Vector2f position = sf::Vector2f(0.f,0.f));
    typedef std::shared_ptr<Laser> missilePtr;
    virtual void update(sf::Time dt) override;
    virtual bool checkCollision(sf::FloatRect targetHitbox) override;
    virtual std::vector<gameObjPtr>& getObjects() override;
    virtual sf::FloatRect getHitbox() const override;
    virtual void killEntity() override;
    std::list<missilePtr> getProjectiles();
    sf::Vector2f handleMovement(sf::Time dt);
    void setPlayerLocation(std::shared_ptr<sf::Vector2f> playerPos);
private:
    gameObjPtr pirhana = std::make_shared<GameObject>(GameObject(GameObject::Type::Pirhana));
    sf::Vector2f _dimensions{64.f,25.f};
    void checkBounds();
    sf::Vector2f directionToPlayer();
    void alignEnemy();
    void fireMissile();

    std::list<missilePtr> _missiles;
    std::vector<gameObjPtr> _gameObjectsMissiles;
    sf::Clock _cooldownTimer;
    sf::Time _missileCooldown = sf::seconds(2.f);
    float _missileSpeed = 200.f;
    float _missileLifetime = 4.f;
    sf::Vector2f _missileDimensions{5.f,5.f};
    std::shared_ptr<sf::Vector2f> _playerPos;
    bool _hasProjectiles = false;

    virtual void move(const sf::Vector2f &movement) override;
    virtual void wrapAround() override;
    float size = 2.5f;
    float movementSpeed = 100.f;
};
#endif