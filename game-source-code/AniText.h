#ifndef ANITEXT_H
#define ANITEXT_H
#include <SFML/Graphics.hpp>
#include "Animatable.h"

class AniText : public sf::Text, public Animatable
{
public:
    /// @brief Settings for horizontal alignment of text
    /// @enum Align
    enum class Align { Centre, Left, Right };
    AniText(){}
    /// @brief Single line initialisation
    ///        The font object lifetime is assumed to match/exceed the text lifetime
    /// @param text String for text to display
    /// @param font Reference to sf::Font
    /// @param size 
    /// @param position 
    /// @param color Fill-Color
    /// @param align Horizontal alignment
    AniText(const std::string& text, sf::Font &font, int size, const sf::Vector2i& position, const sf::Color& color = sf::Color::White, AniText::Align align = AniText::Align::Centre )
    {
        setString(text);
        setFont(font);
        setCharacterSize(size);
        realign(align);
        setPosition(sf::Vector2f(position));
        setFillColor(color);
    }

    /// @brief Re-align the object horizontally
    /// Useful for realiging text after the string has been altered, to maintain the object's relative position
    /// @param align Horizontal alignment
    void realign(AniText::Align align)
    {
        auto textBounds = getLocalBounds();
        switch (align)
        {
        case AniText::Align::Centre:
            setOrigin(textBounds.left + textBounds.width/2.f, textBounds.top  + textBounds.height/2.f);
            break;
        case AniText::Align::Left:
            setOrigin(textBounds.left, textBounds.top + textBounds.height/2.f);
            break;
        case AniText::Align::Right:
            setOrigin(textBounds.left + textBounds.width, textBounds.top + textBounds.height/2.f);
            break;
        default:
            break;
        }
    }
    virtual void wiggle(float wiggleAmount, float speed, sf::Time dt) override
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
        auto colour = getFillColor();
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
        setFillColor(sf::Color(colour));
    }
};

#endif

/////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief Animatable Text object
/// @class AniText
///
/// An Animatable sf::Text object which provides means for single line initialisations (Transforming, aligning, and texturing)
/// reducing clutter.
/// sf::Text methods are callable on this object.
/// This object is sf::Drawable.
/////////////////////////////////////////////////////////////////////////////////////////////////////////////