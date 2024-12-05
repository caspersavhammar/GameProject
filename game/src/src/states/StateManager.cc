#include "states/StateManager.h"

int StateManager::run(RenderWindow* window)
{
    states.push(new MainMenuState(window));
    Clock clock;
    float deltaTime;

    while (!states.empty() && window->isOpen())
    {
        State* current{states.top()};

        deltaTime = clock.restart().asSeconds();
        States result{current->tick(deltaTime)};

        sf::Event event;
        while (window->pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window->close();
            }
        }

        switch (result)
        {
        case Exit:
            break;
        case GamePlay:
            break;
        case Pause:
            break;
        case Upgrade:
            break;
        case GameOver:
            break;
        default:
            break;
        }
    }

    return 0;
}
