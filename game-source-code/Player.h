#ifndef PLAYER_H
#define PLAYER_H
#include <SFML/Graphics.hpp>
#include "Entity.h"

class Player : public Entity {
public:
    Player(float speed = 1.f, float damping = 0.f, float size = 2.f, float verticalRatio = 1.f,
           sf::Vector2f origin = sf::Vector2f(0, 0));
    void update(sf::Time dt = sf::seconds(1.0f));
    virtual void drawEnt(sf::RenderTarget& target, sf::RenderStates states) const override;
    virtual sf::FloatRect getHitbox() const override;
    virtual bool checkCollision(sf::FloatRect targetHitbox) override;
    void handleDirectionalInput(sf::Keyboard::Key key, bool keyState);
    sf::Vector2f handleMovement(sf::Time dt);
    sf::Vector2f getPos();
    bool getAlive();
    void enemyContact();

    GameObject player{GameObject::Type::Dolphin};

private:
    void move(const sf::Vector2f &movement);
    void checkBounds();

    sf::Texture playerTexture;
    sf::Sprite playerSprite;

    sf::Texture gunTexture;
    sf::Sprite gunSprite;


    GameObject gun{GameObject::Type::Gun};

    bool isAlive = true;
    bool aimingRight = false;
    bool movingUp = false;
    bool movingDown = false;
    bool movingLeft = false;
    bool movingRight = false;

    float movementSpeed;
    float movementDamping;
    float verticalSpeedRatio;

    sf::Vector2f hitboxSize{50.f,11.f};
    sf::Vector2f hitboxOffset{18.f,2.f};
    sf::Vector2f _playerDimensions{64.f,25.f};
};

#endif