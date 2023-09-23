#ifndef ENENMY_H
#define ENEMY_H
#include <math.h>
#include "Entity.h"

class Enemy : public Entity {
public:
    Enemy();
    virtual void update(sf::Time dt) override;
    virtual bool checkCollision(sf::FloatRect targetHitbox) override;
    virtual sf::FloatRect getHitbox() const override;
    sf::Vector2f handleMovement(sf::Time dt);
private:
    gameObjPtr pirhana = std::make_shared<GameObject>(GameObject(GameObject::Type::Pirhana));
    sf::Vector2f _dimensions{64.f,25.f};
    void checkBounds();
    virtual void move(const sf::Vector2f &movement) override;
    virtual void wrapAround() override;
    float size = 2.5f;
    float movementSpeed = 5.f;
};
#endif