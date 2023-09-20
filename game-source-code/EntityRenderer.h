#ifndef ENTITYRENDERER_H
#define ENTITYRENDERER_H
#include <SFML/Graphics.hpp>
#include <map>
#include "EntityHandler.h"

class EntityRenderer
{ 
public:
    void drawObjects(EntityHandler& entityHandler)
    {
        for (auto iter : entityHandler.getEntities()){

        }
    }
private:
    void loadTextures();
    std::map<GameObject::Type,std::string> _textures;
//     virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const;
};
#endif