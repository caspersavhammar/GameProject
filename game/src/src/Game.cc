#include "Game.h"

int Game::run(DisplayMode mode) const
{
    RenderWindow* window;

    sf::VideoMode desktop{sf::VideoMode::getDesktopMode()};

    switch (mode)
    {
    case Full:
        window = new RenderWindow(sf::VideoMode(desktop.width, desktop.height), TITLE, sf::Style::Fullscreen);
        break;

    case Max:
        window = new RenderWindow(sf::VideoMode(desktop.width, desktop.height), TITLE);
        break;

    case Small:
        window = new RenderWindow(sf::VideoMode(960, 540), TITLE);
        break;

    default:
        return 1;
    }

    // Disable vsync
    window->setVerticalSyncEnabled(false);

    // Create a view with correct aspect ration in the middle of the screen
    View view;
    view.setSize(WIDTH, HEIGHT);
    view.setCenter(WIDTH / 2, HEIGHT / 2);
    window->setView(view);

    // Important delay, do NOT remove!
    // Gives window time to initialize before checking for user inputs.
    // This prevents window closing right after reopen... Spooky stuff.
    sf::sleep(sf::milliseconds(100));

    StateManager state_manager{window};
    return state_manager.run();
}
