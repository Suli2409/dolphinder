#ifndef ANITEXT_H
#define ANITEXT_H
#include <SFML/Graphics.hpp>
#include "Animatable.h"

class AniText : public sf::Text, public Animatable
{
public:
    enum class Align { Centre, Left, Right };
    AniText(){}
    AniText(const std::string& text, sf::Font &font, int size, const sf::Vector2i& position, const sf::Color& color = sf::Color::White, AniText::Align align = AniText::Align::Centre )
    {
        this->setString(text);
        this->setFont(font);
        this->setCharacterSize(size);
        switch (align)
        {
        case AniText::Align::Centre:
            this->setOrigin(this->getLocalBounds().getSize().x / 2, this->getLocalBounds().getSize().y / 2);
            break;
        case AniText::Align::Left:
            this->setOrigin(0, this->getLocalBounds().getSize().y / 2);
            break;
        case AniText::Align::Right:
            this->setOrigin(this->getLocalBounds().getSize().x, this->getLocalBounds().getSize().y / 2);
            break;
        default:
            break;
        }
        this->setPosition(sf::Vector2f(position));
        this->setFillColor(color);
    }
    void wiggle(float wiggleAmount, float speed, sf::Time dt)
    {
        auto angle = getRotation();
        speed = isClockwise ? speed : -speed;

        if (angle > wiggleAmount && angle < 180 && isClockwise)
            isClockwise = false;
        else if ((angle - 360) < -wiggleAmount && angle > 180 && !isClockwise)
            isClockwise = true;

        rotate(speed * dt.asSeconds());
    }

    void colourLerp(sf::Color colour1, sf::Color colour2, float speed, sf::Time dt)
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