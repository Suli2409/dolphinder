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
}

void Animatable::colourLerp(sf::Sprite& object, sf::Color colour1, sf::Color colour2, float speed, sf::Time dt)
{
    colourTarget = isColour ? colour1 : colour2;
    auto colour = object.getColor();
    auto r = ((colourTarget.r - colour.r) * speed * dt.asSeconds());
    auto g = ((colourTarget.g - colour.g) * speed * dt.asSeconds());
    auto b = ((colourTarget.b - colour.b) * speed * dt.asSeconds());
    auto a = ((colourTarget.a - colour.a) * speed * dt.asSeconds());
    colour.r += r < 0 ? floor(r) : ceil(r);
    colour.g += g < 0 ? floor(g) : ceil(g);
    colour.b += b < 0 ? floor(b) : ceil(b);
    colour.a += a < 0 ? floor(a) : ceil(a);
    if(colour == colourTarget)
        isColour = !isColour;
    object.setColor(sf::Color(colour));
}

void Animatable::colourLerp(sf::Text& object, sf::Color colour1, sf::Color colour2, float speed, sf::Time dt)
{
    colourTarget = isColour ? colour1 : colour2;
    auto colour = object.getFillColor();
    auto r = ((colourTarget.r - colour.r) * speed * dt.asSeconds());
    auto g = ((colourTarget.g - colour.g) * speed * dt.asSeconds());
    auto b = ((colourTarget.b - colour.b) * speed * dt.asSeconds());
    auto a = ((colourTarget.a - colour.a) * speed * dt.asSeconds());
    colour.r += r < 0 ? floor(r) : ceil(r);
    colour.g += g < 0 ? floor(g) : ceil(g);
    colour.b += b < 0 ? floor(b) : ceil(b);
    colour.a += a < 0 ? floor(a) : ceil(a);
    if(colour == colourTarget)
        isColour = !isColour;
    object.setFillColor(sf::Color(colour));
}