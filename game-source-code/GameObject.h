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
    GameObject(GameObject::Type type) : _objectType(type) {}

    GameObject::Type getType() { return _objectType; }

private:
    const Type _objectType;
};
#endif