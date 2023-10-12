#ifndef ANIMATABLE_H
#define ANIMATABLE_H
#include <SFML/Graphics.hpp>
#include <math.h>

class Animatable
{
public:
    /// @brief Rotate the Animatable side-to-side
    /// @param wiggleAmount The angle in degrees to rotate to either side
    /// @param speed A speed modifier to rotate at
    /// @param dt Current update time-delta for fixed time-step movement
    virtual void wiggle(float wiggleAmount, float speed, sf::Time dt) = 0;

    /// @brief Linear interpolate the Animatable between two fill-colours
    /// @param colour1
    /// @param colour2 
    /// @param speed Colour cycle speed
    /// @param dt Current update time-delta for fixed time-step movement
    virtual void colourLerp(sf::Color colour1, sf::Color colour2, float speed, sf::Time dt) = 0;
    virtual ~Animatable(){};
protected:
    /// @brief Current rotation direction of element
    bool isClockwise = true;
    /// @brief Current moving position of element
    bool isDown = true;
    /// @brief Current moving position of element
    bool isRight = true;
    /// @brief Flag indicating if the element is set to a target colour
    bool isColour = true;
    /// @brief A target colour to which to interpolate
    sf::Color colourTarget;
};

#endif

/////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief Base class for Animatable objects with predefined animations and corresponding animation flags
/// @class Animatable
///
/// Animatable is a simple base class that allows drawable derived objects such
/// as AniSprite and AniText to be combined into Animation groups and animated all-at-once.
/// Clearing up the clutter of holding animation flags and implementing animations for each object manually.
/////////////////////////////////////////////////////////////////////////////////////////////////////////////