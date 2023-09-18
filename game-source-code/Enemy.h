#ifndef ENENMY_H
#define ENEMY_H
#include <math.h>
#include "Entity.h"

class Enemy : public Entity {
public:
    Enemy();
    Enemy(const Enemy& e);
    virtual void drawEnt(sf::RenderTarget& target, sf::RenderStates states) const override;
    virtual void update(sf::Time dt) override;
    virtual bool checkCollision(sf::FloatRect targetHitbox) override;
    virtual sf::FloatRect getHitbox() const override;
    sf::Vector2f handleMovement(sf::Time dt);
private:
    void checkBounds();
    virtual void move(const sf::Vector2f &movement) override;
    float size = 2.5f;
    float movementSpeed = 5.f;
};
#endif