#ifndef PLAYER_H
#define PLAYER_H
#include <SFML/Graphics.hpp>

class Player
{
public:
    Player();
    Player(float speed);
    void update();
    void drawPlayer(sf::RenderWindow &window);
    void move(const sf::Vector2f &movement);
    void handleDirectionalInput(sf::Keyboard::Key key, bool keyState);
    sf::Vector2f handleMovement();
    sf::Vector2f getPos();

private:
    sf::CircleShape playerSprite;
    sf::Vector2f nextMovement;

    bool movingUp = false;
    bool movingDown = false;
    bool movingRight = false;
    bool movingLeft = false;
    float movementSpeed;
};

#endif