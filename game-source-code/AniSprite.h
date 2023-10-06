#ifndef ANISPRITE_H
#define ANISPRITE_H
#include <SFML/Graphics.hpp>
#include "Animatable.h"

class AniSprite : public sf::Sprite, public Animatable
{
public:
    AniSprite(){}
    /// @brief Single line initialisation - the origin is set to the centre of the Sprite
    ///        The texture object lifetime is assumed to match/exceed the sprites lifetime
    /// @param texture Reference to sf::Texture
    /// @param scale Vector scale factor for x and y scale
    /// @param position 
    /// @param color Sprite Fill-color
    AniSprite(const sf::Texture &texture,const sf::Vector2f& scale, const sf::Vector2f& position, const sf::Color& color)
    {
        setTexture(texture);
        setScale(scale);
        setOrigin(getLocalBounds().getSize()/2.f);
        setPosition(position);
        setColor(color);
    }

    virtual void wiggle(float wiggleAmount, float speed, sf::Time dt)  override
    {
        auto angle = getRotation();
        speed = isClockwise ? speed : -speed;

        if (angle > wiggleAmount && angle < 180 && isClockwise)
            isClockwise = false;
        else if ((angle - 360) < -wiggleAmount && angle > 180 && !isClockwise)
            isClockwise = true;

        rotate(speed * dt.asSeconds());
    }
    virtual void colourLerp(sf::Color colour1, sf::Color colour2, float speed, sf::Time dt) override
    {
        colourTarget = isColour ? colour1 : colour2;
        auto colour = getColor();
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
        setColor(sf::Color(colour));
    }
};

#endif

/////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief Animatable Sprite object
/// @class AniSprite
///
/// An Animatable sf::Sprite object which provides means for single line initialisations (Transforming, aligning, and texturing)
/// reducing clutter.
/// sf::Sprite methods are callable on this object.
/// This object is sf::Drawable.
/////////////////////////////////////////////////////////////////////////////////////////////////////////////