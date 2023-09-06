#include "EntityHandler.h"

bool EntityHandler::addEntity(entPtr entity)
{
    entities.push_back(std::move(entity));
    return true;
}

void EntityHandler::update(sf::Time dt)
{
    for (auto iter = entities.begin(); iter != entities.end(); iter++)
    {
        (*iter)->update(dt);
    }
}

void EntityHandler::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
    for (auto iter = entities.begin(); iter != entities.end(); iter++)
    {
        (*iter)->drawEnt(target, states);
    }
}

