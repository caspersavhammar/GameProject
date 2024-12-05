#include "states/StateManager.h"

int StateManager::run(RenderWindow* window)
{
    states.push(new MainMenuState(window));

    auto const target{milliseconds(1000.0 / FPS)};

    Clock clock;
    float delta;

    while (!states.empty() && window->isOpen())
    {
        State* current = states.top();

        if (inputManager.getGameState() != current)
        {
            inputManager.setGameState(current);
        }

        inputManager.tick();
        handleEvents(window);

        delta = clock.restart().asSeconds();
        States result{current->tick(delta)};
        current->draw();

        auto wait{target - clock.getElapsedTime()};
        sf::sleep(wait);

        if (result == current->state)
        {
            continue;
        }

        switch (result)
        {
        case Exit:
            states.pop();
            break;
        case GamePlay:
            states.push(new GameState(window));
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

void StateManager::handleEvents(RenderWindow* window) const
{
    sf::Event event;
    while (window->pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
        {
            window->close();
        }
        else if (event.type == sf::Event::Resized)
        {
            handleResize(window);
        }
    }
}

void StateManager::handleResize(RenderWindow* window) const
{
    // Get window size
    sf::Vector2f size{window->getSize()};

    // Calculate window aspect ratio
    float windowRatio{static_cast<float>(size.x) / size.y};

    // Get the game view
    sf::View view = window->getView();

    // Offsets + Scaling
    float x, y, width, height;

    // Window is wider than target aspect ratio
    if (windowRatio > RATIO)
    {
        x = (1 - RATIO / windowRatio) / 2.0;
        y = 0.0;
        width = RATIO / windowRatio;
        height = 1.0;
    }
    // Window is taller than target aspect ratio
    else
    {
        x = 0.0;
        y = (1 - windowRatio / RATIO) / 2.0;
        width = 1.0;
        height = windowRatio / RATIO;
    }

    view.setViewport(sf::FloatRect(x, y, width, height));

    window->setView(view);
}
