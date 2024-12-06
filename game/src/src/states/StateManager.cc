#include "states/StateManager.h"

StateManager::StateManager(RenderWindow* window) : window{window} {}

StateManager::~StateManager()
{
    delete window;
}

int StateManager::run()
{
    states.push(new MainMenuState(window));
    Time const target{sf::milliseconds(1000.0 / FPS)};
    Clock clock;

    while (!states.empty() && window->isOpen())
    {
        State* current{states.top()};
        updateInputState(current);

        handleEvents();
        handleInput(inputManager.getEvents());

        float delta{clock.restart().asSeconds()};
        States result{current->tick(delta)};
        current->draw();

        limitFrameRate(clock, target);
        handeStateChange(result);
    }

    return 0;
}

void StateManager::limitFrameRate(Clock const& clock, Time const& target) const
{
    auto wait{target - clock.getElapsedTime()};
    sf::sleep(wait);
}

void StateManager::updateInputState(State* current)
{
    if (inputManager.getGameState() != current)
        inputManager.setGameState(current);

    inputManager.tick();
}

void StateManager::handeStateChange(States const result)
{
    if (result == states.top()->getState())
        return;

    switch (result)
    {
    case Exit:
        popState();
        break;
    case GamePlay:
        pushState(new GameState(window));
        break;
    case Pause:
        pushState(new PauseState(window));
        break;
    case Upgrade:
        pushState(new UpgradeState(window));
        break;
    case GameOver:
        popState();
        pushState(new GameOverState(window));
        break;
    default:
        break;
    }
}

void StateManager::handleEvents() const
{
    sf::Event event;
    while (window->pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
            window->close();

        else if (event.type == sf::Event::Resized)
            handleResize();
    }
}

void StateManager::handleResize() const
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
    if (states.empty())
        return;

    GameState* gameState = dynamic_cast<GameState*>(states.top());

    if (gameState)
    {
        for (const auto& event : inputEvents)
        {
            gameState->handleInput(event);
        }
    }

    // for (const auto& event : inputEvents)
    // {
    //     switch (event.type)
    //     {
    //     case InputEvent::Move:
    //         cout << "Moving in direction: " << event.direction.x << ", " << event.direction.y << endl;
    //         break;
    //     case InputEvent::Shoot:
    //         cout << "Shooting towards position: " << event.mousePos.x << ", " << event.mousePos.y << endl;
    //         break;
    //     case InputEvent::Attack:
    //         cout << "Attack" << endl;
    //         break;
    //     case InputEvent::Pause:
    //         cout << "Pausing" << endl;
    //         break;
    //     default:
    //         break;
    //     }
    // }
}

void StateManager::pushState(State* state)
{
    states.push(state);
}

void StateManager::popState()
{
    if (!states.empty())
    {
        State* old{states.top()};
        states.pop();
        delete old;
    }
}
