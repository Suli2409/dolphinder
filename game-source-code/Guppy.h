#ifndef GUPPY_H
#define GUPPY_H
#include "Enemy.h"

class Guppy : public Enemy {
public:
    Guppy(sf::Vector2f position = sf::Vector2f(0.f,0.f), std::shared_ptr<sf::Vector2f> playerLocation = std::make_shared<sf::Vector2f>(sf::Vector2f(0,0)), std::shared_ptr<sf::FloatRect> bounds = std::make_shared<sf::FloatRect>(sf::FloatRect{-FLT_MAX/2,-FLT_MAX/2,FLT_MAX,FLT_MAX}));
    virtual void update(sf::Time dt) override;
private:
    const sf::Vector2f _dimensions{10.f,8.f};

    virtual void move(const sf::Vector2f &movement) override;
    virtual sf::Vector2f handleMovement(sf::Time dt) override;
    float size = 2.5f;
    float movementSpeed = 400.f;
};
#endif