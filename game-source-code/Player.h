#if !defined(PLAYER_H)
#define PLAYER_H
#include <SFML/Graphics.hpp>

class Player
{
public:
    Player();
    void drawPlayer(sf::RenderWindow &window);

private:
    sf::CircleShape playerSprite; 
};

#endif