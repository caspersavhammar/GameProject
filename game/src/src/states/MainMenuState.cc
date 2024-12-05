#include "states/MainMenuState.h"

MainMenuState::MainMenuState(RenderWindow* window) : State(window)
{
    begin();
}

States MainMenuState::tick(float deltaTime)
{
    return States::MainMenu;
}

void MainMenuState::draw() const
{
    window->clear();
    window->draw(bg);
    window->draw(name);
    window->draw(start);
    window->display();
}

void MainMenuState::begin()
{
    if (!font.loadFromFile("assets/pixel.ttf"))
    {
        throw OpenFileException();
    }

    bg.setSize(Vector2f(WIDTH, HEIGHT));
    bg.setFillColor(Color::White);

    name.setFillColor(Color::Red);
    name.setCharacterSize(64);
    sf::FloatRect nameBounds{name.getLocalBounds()};
    name.setOrigin(nameBounds.width / 2, nameBounds.height / 2);
    name.setPosition(WIDTH / 2, HEIGHT / 4);

    start.setFillColor(Color::Black);
    start.setCharacterSize(32);
    sf::FloatRect startBounds{start.getLocalBounds()};
    start.setOrigin(startBounds.width / 2, startBounds.height / 2);
    start.setPosition(WIDTH / 2, HEIGHT / 2.5);
}

void MainMenuState::end() {}
