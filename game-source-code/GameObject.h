#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H
#include <SFML/Graphics.hpp>

class GameObject : public sf::Transformable
{ 
public:
    enum struct Type
    {
        Dolphin,
        Gun,
        Pirhana,
    };
private:
    Type _objectType;
};
#endif