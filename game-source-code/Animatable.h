#ifndef ANIMATABLE_H
#define ANIMATABLE_H
#include <SFML/Graphics.hpp>
#include <math.h>

class Animatable
{
public:
    virtual void wiggle(float wiggleAmount, float speed, sf::Time dt) = 0;
    virtual void colourLerp(sf::Color colour1, sf::Color colour2, float speed, sf::Time dt) = 0;
    virtual ~Animatable(){};
protected:
    bool isClockwise = true;
    bool isDown = true;
    bool isRight = true;
    bool isColour = true;
    sf::Color colourTarget;
};

#endif