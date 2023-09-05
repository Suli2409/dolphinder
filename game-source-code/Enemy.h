#ifndef ENENMY_H
#define ENEMY_H
#include "Entity.h"

class Enemy : public Entity
{
public:
    Enemy();
    Enemy(const Enemy& e);
    virtual void drawEnt(sf::RenderTarget& target, sf::RenderStates states) const override;
private:
    sf::Texture enemyTexture;
    sf::Sprite enemySprite;
};
#endif