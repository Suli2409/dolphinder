#ifndef ANIMATABLE_H
#define ANIMATABLE_H
#include <SFML/Graphics.hpp>

class Animatable
{
public:
    virtual void wiggle(sf::Transformable& object, float wiggleAmount, float speed, sf::Time dt);
    virtual ~Animatable(){};
private:
    bool isClockwise = true;
    bool isDown = true;
    bool isRight = true;
};

#endif