#ifndef ANIMATABLE_H
#define ANIMATABLE_H
#include <SFML/Graphics.hpp>
#include <math.h>

class Animatable
{
public:
    virtual void wiggle(sf::Transformable& object, float wiggleAmount, float speed, sf::Time dt);
    virtual void colourLerp(sf::Sprite& object, sf::Color color1, sf::Color color2, float speed, sf::Time dt);
    virtual void colourLerp(sf::Text& object, sf::Color color1, sf::Color color2, float speed, sf::Time dt);
    virtual ~Animatable(){};
private:
    bool isClockwise = true;
    bool isDown = true;
    bool isRight = true;
    bool isColour = true;
    sf::Color colourTarget;
};

#endif