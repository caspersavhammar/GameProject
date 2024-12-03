#include "StateManager.h"

States StateManager::run(RenderWindow* window)
{
    states.push(new MainMenuState(window));
    Clock clock;
    auto const target{milliseconds(1000.0 / FPS)};

    while (!states.empty())
    {
        State* current{states.top()};
        States result{current->tick(0.0)};

        switch (result)
        {
        case ExitState:
            break;

        case GameState:
            break;

        default:
            break;
        }
    }
}
