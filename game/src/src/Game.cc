#include "Game.h"

int Game::run() const
{
    RenderWindow* window = new RenderWindow(sf::VideoMode(WIDTH, HEIGHT), TITLE);
    StateManager state_manager{};
    return state_manager.run(window);
}
