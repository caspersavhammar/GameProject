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

        // Kontrollera att inputManager använder rätt State.
        if (inputManager.getGameState() != current)
            inputManager.setGameState(current);

        handleEvents(window, inputManager);
        inputManager.tick();
        handleInput(inputManager.getEvents());

        delta = clock.restart().asSeconds();
        States result{current->tick(delta)};
        current->draw();

        auto wait{target - clock.getElapsedTime()};
        sf::sleep(wait);

        if (result == current->state)
        {
            continue;
        }

        State* old{};

        switch (result)
        {
        case Exit:
            old = states.top();
            states.pop();
            delete old;
            break;
        case GamePlay:
            states.push(new GameState(window));
            break;
        case Pause:
            states.push(new PauseState(window));
            break;
        case Upgrade:
            states.push(new UpgradeState(window));
            break;
        case GameOver:
            old = states.top();
            states.pop();
            delete old;
            states.push(new GameOverState(window));
            break;
        default:
            break;
        }
    }

    return 0;
}

void StateManager::handleEvents(RenderWindow* window, InputManager inputManager) const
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
        else if (event.type == sf::Event::KeyPressed)
        {
        }
    }
}

void StateManager::handleResize(RenderWindow* window) const
{
    sf::Vector2f size{window->getSize()};
    float windowRatio{static_cast<float>(size.x) / size.y};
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

void StateManager::handleInput(const vector<InputEvent>& inputEvents)
{
    for (const auto& event : inputEvents)
    {
        switch (event.type)
        {
        case InputEvent::Move:
            cout << "Moving in direction " << event.direction.x << ", " << event.direction.y << endl;
            break;
        case InputEvent::Attack:
            cout << "Attack" << endl;
            break;
        case InputEvent::Pause:
            cout << "Pausing" << endl;
            break;
        case InputEvent::Shoot:
            cout << "Shooting" << endl;
            break;
        }
    }
}
