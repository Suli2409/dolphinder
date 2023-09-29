#ifndef PIRHANA_H
#define PIRHANA_H
#include <math.h>
#include <list>
#include "Enemy.h"
#include "Laser.h"

class Pirhana : public Enemy {
public:
    typedef std::shared_ptr<Laser> missilePtr;
    Enemy(sf::Vector2f position = sf::Vector2f(0.f,0.f));
    virtual void update(sf::Time dt) override;
    virtual std::vector<gameObjPtr>& getObjects() override;
    virtual void killEntity() override;
    std::list<missilePtr> getProjectiles();
    sf::Vector2f handleMovement(sf::Time dt);
    void setPlayerLocation(std::shared_ptr<sf::Vector2f> playerPos);
private:
    gameObjPtr pirhana = std::make_shared<GameObject>(GameObject(GameObject::Type::Pirhana));
    const sf::Vector2f _dimensions{64.f,25.f};
    void checkBounds();
    sf::Vector2f directionToPlayer();
    void alignEnemy();
    void fireMissile();

    const sf::Time _missileCooldown = sf::seconds(2.f);
    const float _missileSpeed = 200.f;
    const float _missileLifetime = 4.f;
    const sf::Vector2f _missileDimensions{5.f,5.f};
    std::list<missilePtr> _missiles;
    std::vector<gameObjPtr> _gameObjectsMissiles;
    sf::Clock _cooldownTimer;
    std::shared_ptr<sf::Vector2f> _playerPos;
    bool _hasProjectiles = false;

    virtual void move(const sf::Vector2f &movement) override;
    float size = 2.5f;
    float movementSpeed = 100.f;
};
#endif