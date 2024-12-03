#include "states/StateManager.h"

States StateManager::run(RenderWindow* window)
{
    states.push(new MainMenuState(window));
    Clock clock;
    float deltaTime;

    while (!states.empty())
    {
        State* current{states.top()};

        deltaTime = clock.restart().asSeconds();
        States result{current->tick(deltaTime)};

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

    return States::Exit;
}
