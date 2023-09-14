#ifndef PLAYER_H
#define PLAYER_H
#include <SFML/Graphics.hpp>

class Player
{
public:
    Player(float speed = 1.f, float damping = 0.f, float size = 2.f, float verticalRatio = 1.f,
            sf::Vector2f origin = sf::Vector2f(0,0));
    void update(sf::Time dt = sf::seconds(1.0f));
    void drawPlayer(sf::RenderWindow &window);
    void handleDirectionalInput(sf::Keyboard::Key key, bool keyState);
    sf::Vector2f handleMovement(sf::Time dt);
    sf::Vector2f getPos();
    void setBounds(sf::FloatRect& currBounds);

private:
    void move(const sf::Vector2f &movement);
    void checkBounds();

    sf::Texture playerTexture;
    sf::Sprite playerSprite;

    sf::Texture gunTexture;
    sf::Sprite gunSprite;

    bool aimingRight = false;
    bool movingUp = false;
    bool movingDown = false;
    bool movingLeft = false;
    bool movingRight = false;

    float movementSpeed;
    float movementDamping;
    float verticalSpeedRatio;
    sf::Vector2f movementVector = sf::Vector2f(0.f, 0.f);

    sf::FloatRect* bounds = nullptr;
};

#endif