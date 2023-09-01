#ifndef PLAYER_H
#define PLAYER_H
#include <SFML/Graphics.hpp>

class Player
{
public:
    Player();
    void drawPlayer(sf::RenderWindow &window);
    void move(sf::Vector2f movement);
    sf::Vector2f getPos();

private:
    sf::CircleShape playerSprite;
};

#endif