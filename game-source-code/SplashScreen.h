#ifndef SPLASHSCREEN_H
#define SPLASHSCREEN_H
#include <SFML/Graphics.hpp>
#include <map>
#include "StateManager.h"
#include "AniText.h"
#include "AniSprite.h"
#include "GameState.h"
#include "MainMenu.h"

class SplashScreen : public GameState
{
    typedef std::map<std::string, AniText> TextMap;
    typedef std::map<std::string, sf::Texture> TextureMap;
    typedef std::map<std::string, AniSprite> SpriteMap;
public:
    SplashScreen(){};
    bool exit(){return true;}
    virtual bool start() override;
    virtual void update(sf::Time dt) override;
    virtual void handleEvents(sf::Event& event) override;
    virtual void handleInputs(sf::Keyboard::Key key, bool state) override;
    virtual void render(sf::RenderWindow& window) override;
private:
    template <typename T>
    void drawObjects(sf::RenderWindow& window, std::map<std::string,T>& map);
    sf::Font titleFont;
    TextMap textMap;
    TextureMap textures;
    SpriteMap sprites;
    StateManager* sm = StateManager::get();
};
#endif