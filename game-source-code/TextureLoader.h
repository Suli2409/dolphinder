#ifndef TEXTURELOADER_H
#define TEXTURELOADER_H
#include <map>
#include "GameObject.h"

class TextureLoader
{
public:
    TextureLoader()
    {
        loadTextures();
    }

    /// @brief Gets the texture associated with a specific game object type.
    /// @param type The type of the game object.
    /// @return A reference to the texture associated with the specified type.
    sf::Texture& getTextureFromType(GameObject::Type type)
    {
        return _textures[type];
    }

private:
    void loadTextures()
    {
        _textures[GameObject::Type::Dolphin].loadFromFile("resources/DolphinIdle.png");
        _textures[GameObject::Type::Gun].loadFromFile("resources/Gun.png");
        _textures[GameObject::Type::Pirhana].loadFromFile("resources/Enemy.png");
        _textures[GameObject::Type::Laser].loadFromFile("resources/Laser.png");
        _textures[GameObject::Type::Missile].loadFromFile("resources/Missile.png");
        _textures[GameObject::Type::Shield].loadFromFile("resources/Bubble.png");
        _textures[GameObject::Type::Oxygen].loadFromFile("resources/Tank.png");
        _textures[GameObject::Type::Grouper].loadFromFile("resources/Grouper.png");
        _textures[GameObject::Type::Guppy].loadFromFile("resources/Guppy.png");
        _textures[GameObject::Type::Bomber].loadFromFile("resources/Guppy.png");
        _textures[GameObject::Type::Bomb].loadFromFile("resources/Bomb.png");
        _textures[GameObject::Type::Diver].loadFromFile("resources/Diver.png");
    }

    std::map<GameObject::Type,sf::Texture> _textures;
};
#endif

/// @class TextureLoader
/// @brief Manages the retrieval, and storing of textures