#include "Application.h"
#define WINDOW_SIZE_X 1280
#define WINDOW_SIZE_Y 720
#define FULLSCREEN_SIZE_X 1600
#define FULLSCREEN_SIZE_Y 900

Application::Application() : window(sf::VideoMode(WINDOW_SIZE_X, WINDOW_SIZE_Y), "Dolphinder", sf::Style::Titlebar | sf::Style::Close | sf::Style::Resize)
{
    window.setVerticalSyncEnabled(true);
    sf::Vector2u currWindowSize(window.getSize());
}
void Application::loop()
{
    sm->context.setWindowContext(window);
    sf::Clock clock;
    sf::Time timeSinceLastUpdate = sf::Time::Zero;
    sm->setNextState(std::make_shared<SplashScreen>());
    sm->changeState();
    while (window.isOpen())
    {
        timeSinceLastUpdate += clock.restart();
        while (timeSinceLastUpdate > frameTime)
        {
            timeSinceLastUpdate -= frameTime;
            handleEvents();
            update(frameTime);
            processState();
        }
        render();
    }
}

void Application::update(sf::Time dt)
{
    sm->getCurrentState()->update(dt);
}

void Application::render()
{
    window.clear();
    sm->getCurrentState()->render();
    window.display();
}

void Application::handleEvents()
{
    sf::Event event;
    while (window.pollEvent(event))
    {
        switch (event.type)
        {

        case sf::Event::KeyPressed:
            handleInputs(event.key.code, true);
            sm->getCurrentState()->handleEvents(event);
            break;

        case sf::Event::KeyReleased:
            handleInputs(event.key.code, false);
            sm->getCurrentState()->handleEvents(event);
            break;

        case sf::Event::Closed:
            window.close();
            break;

        case sf::Event::Resized:
            {
                auto newWindowSize = window.getSize();
                auto newAspect = static_cast<float>(newWindowSize.x) / static_cast<float>(newWindowSize.y);
                if(newAspect != 16.f/9.f){
                    if(currWindowSize.x != newWindowSize.x){
                        window.setSize(sf::Vector2u(newWindowSize.x,newWindowSize.x/(16.f/9.f)));
                    } else if(currWindowSize.y != newWindowSize.x){
                        window.setSize(sf::Vector2u(newWindowSize.y*(16.f/9.f),newWindowSize.y));
                    }
                }
                newWindowSize = window.getSize();
                if(newWindowSize.x > 1600 || newWindowSize.y > 900){
                    window.setSize(sf::Vector2u(1600,900));
                }
                currWindowSize = window.getSize();
                break;
            }

        default:
            sm->getCurrentState()->handleEvents(event);
            break;
        }
    }
}

void Application::handleInputs(sf::Keyboard::Key key, bool state)
{
    switch (key)
    {
    case sf::Keyboard::F11:
        if (!state){toggleFullscreen();}
        break;

    case sf::Keyboard::Escape:
        if (!state){window.close();}
        break;
        
    default:
        sm->getCurrentState()->handleInputs(key,state);
        break;
    }
}

void Application::toggleFullscreen()
{
    window.create(isFullscreen ? sf::VideoMode(WINDOW_SIZE_X,WINDOW_SIZE_Y) : sf::VideoMode(FULLSCREEN_SIZE_X,FULLSCREEN_SIZE_Y), isFullscreen ? "Dolphinder" : "DolphinderFS", isFullscreen ? (sf::Style::Titlebar | sf::Style::Close |sf::Style::Resize) : sf::Style::Fullscreen);
    isFullscreen = !isFullscreen;
}

void Application::processState()
{
    sm->changeState();
}