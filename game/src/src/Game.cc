#include "Game.h"

int Game::run() const
{
    RenderWindow* window = new RenderWindow(sf::VideoMode(WIDTH, HEIGHT), TITLE);

    StateManager state_manager{};
    while (window->isOpen())
    {
        state_manager.run(window);
    }

    return 0;
}
