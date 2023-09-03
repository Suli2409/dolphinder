#ifndef PLAYER_H
#define PLAYER_H
#include <SFML/Graphics.hpp>

class Player
{
public:
    Player();
    Player(float speed);
    Player(float speed, sf::Vector2f origin);
    void update(sf::Time dt = sf::seconds(1.0f));
    void drawPlayer(sf::RenderWindow &window);
    void handleDirectionalInput(sf::Keyboard::Key key, bool keyState);
    sf::Vector2f handleMovement(sf::Time dt);
    sf::Vector2f getPos();

private:
    void move(const sf::Vector2f &movement);
    sf::CircleShape playerSprite;

    bool movingUp = false;
    bool movingDown = false;
    bool movingRight = false;
    bool movingLeft = false;
    float movementSpeed;
};

#endif