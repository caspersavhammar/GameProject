#include "Game.h"

int Game::run() const
{
    // Get the current display/desktop
    sf::VideoMode desktop{sf::VideoMode::getDesktopMode()};

    // Create a fullscreen window with a "titlebar"
    RenderWindow* window = new RenderWindow(sf::VideoMode(desktop.width, desktop.height), TITLE);

    // Create a view with correct aspect ration in the middle of the screen
    sf::View view;
    view.setSize(WIDTH, HEIGHT);
    view.setCenter(WIDTH / 2, HEIGHT / 2);
    window->setView(view);

    StateManager state_manager{window};
    return state_manager.run();
}
