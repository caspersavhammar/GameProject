#include "states/StateManager.h"

int StateManager::run(RenderWindow* window)
{
    states.push(new MainMenuState(window));

    auto const target{milliseconds(1000.0 / FPS)};

    Clock clock;
    float delta;

    while (!states.empty() && window->isOpen())
    {
        State* current{states.top()};

        if (inputManager.currentGState != current)
        {
            inputManager.currentGState = current;
        }
        inputManager.tick();

        // TODO: Temporary code, remove when Inputmanager is implemented
        sf::Event event;
        while (window->pollEvent(event))
            if (event.type == sf::Event::Closed)
                window->close();

        delta = clock.restart().asSeconds();

        States result{current->tick(delta)};
        current->draw();

        switch (result)
        {
        case Exit:
            states.pop();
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

        auto wait{target - clock.getElapsedTime()};
        sf::sleep(wait);
    }

    return 0;
}
