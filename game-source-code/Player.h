#ifndef PLAYER_H
#define PLAYER_H
#include <SFML/Graphics.hpp>
#include <memory>
#include <list>
#include <math.h>
#include "Entity.h"
#include "Laser.h"

class Player : public Entity {
public:
    typedef std::shared_ptr<Laser> laserPtr;

    /// @brief Direction enum for use as a fixed parameter for movement member functions
    /// @enum Direction
    enum struct Direction
    {
        Up,
        Down,
        Right,
        Left
    };

    Player(float speed = 1.f, float damping = 0.f, float size = 2.f, float verticalRatio = 1.f,
           sf::Vector2f origin = sf::Vector2f(0, 0));
    void update(sf::Time dt = sf::seconds(1.0f));
    virtual sf::FloatRect getHitbox() const override;
    virtual std::vector<gameObjPtr>& getObjects() override;

    /// @brief Player Position
    /// @return sf::Vector2f of Player coordinates
    sf::Vector2f getPos();

    /// @brief Set Player movement for a Direction
    /// @param direction 
    /// @param isMoving If Player should move in this direction or not
    void movePlayer(Direction direction, bool isMoving);

    /// @brief Set Player aim direction
    /// @param right Should aim to the right
    /// @param left Should aim to the left
    void aimPlayer(bool right, bool left);

    /// @brief Make Player fire a laser
    /// @param firing 
    void fireLaser(bool firing);

    /// @brief Return the Lasers currently existing to the Player
    /// @return List of Laser Objects
    std::list<laserPtr>& getLasers();

    /// @return Number of Player shields remaining
    int getShieldCount();

    /// @brief The time ratio of Shield remaining to total Shield time
    /// @return float between 0 and 1
    float getShieldRemaining();

    /// @brief Make Player activate the shield
    void activateShield();

    /// @brief Refill the Players Oxygen(Fuel) Level
    void refillOxygen();

    /// @brief The ratio of Oxygen remaining to maximum Oxygen
    /// @return float between 0 and 1
    float getOxygenRemaining();

private:
    sf::Vector2f handleMovement(sf::Time dt);
    void handleAiming();
    virtual void move(const sf::Vector2f &movement) override;
    void alignPlayer();
    void checkBounds();
    void spawnLaser();
    void handleShield();

    bool _shieldActive = false;
    int _shieldCount = 3;
    sf::Clock _shieldTimer;
    const sf::Time _shieldLifespan = sf::seconds(700.5f);

    gameObjPtr player = std::make_shared<GameObject>(GameObject(GameObject::Type::Dolphin));
    gameObjPtr gun = std::make_shared<GameObject>(GameObject(GameObject::Type::Gun));
    gameObjPtr shield = std::make_shared<GameObject>(GameObject(GameObject::Type::Shield));

    std::list<laserPtr> lasers; 
    std::vector<gameObjPtr> _gameObjectsLasers;

    bool aimingRight = false;
    bool movingUp = false;
    bool movingDown = false;
    bool movingLeft = false;
    bool movingRight = false;
    bool isFiring = false;

    float movementSpeed;
    float movementDamping;
    float verticalSpeedRatio;

    const sf::Vector2f _hitboxSize{50.f,11.f};
    const sf::Vector2f _hitboxOffset{18.f,2.f};
    const sf::Vector2f _playerDimensions{64.f,25.f};

    sf::Clock _cooldownTimer;
    const sf::Time _laserCooldown = sf::seconds(0.2f);
    const float _laserSpeed = 2000.f;
    const sf::Vector2f _laserDimensions{1.f,1.f};
    const sf::Vector2f _laserHitbox{50.f,30.f};
    sf::Time _laserLifetime = sf::seconds(0.5f);

    const float _fallingSpeed = 10.f;
    const float _oxygenDepletion = 5.f;
    const float _maxOxygenLevel = 100.f;
    float _oxygenLevel = _maxOxygenLevel;
};

#endif