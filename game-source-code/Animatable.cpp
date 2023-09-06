#include "Animatable.h"

void Animatable::wiggle(sf::Transformable& object, float wiggleAmount, float speed, sf::Time dt)
{
    auto angle = object.getRotation();

    speed = isClockwise ? speed : -speed;

    if (angle > wiggleAmount && angle < 180 && isClockwise)
        isClockwise = false;
    else if ((angle - 360) < -wiggleAmount && angle > 180 && !isClockwise)
        isClockwise = true;

    object.rotate(speed * dt.asSeconds());
};