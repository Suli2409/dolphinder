#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H
#include <SFML/Graphics.hpp>

class GameObject : public sf::Transformable
{ 
public:
    /// @brief A unique GameObject differentiator Type
    /// @enum Type
    enum struct Type
    {
        Dolphin,
        Gun,
        Shield,
        Pirhana,
        Laser,
        Missile,
        Oxygen,
        Grouper,
        Guppy,
        Bomber,
        Bomb,
        Diver,
    };

    /// @brief Constructor for GameObject class specifying the GameObject::Type
    /// @param type 
    GameObject(GameObject::Type type) : _objectType(type) {}

    /// @brief Gets the type of the GameObject.
    /// @return The GameObject::Type of the GameObject.
    GameObject::Type getType() { return _objectType; }

private:
    const Type _objectType;
};
#endif

/// @class GameObject
/// @brief Inherits from sf::Transformable, forms a representation of an Entity with its current transformation and Type.