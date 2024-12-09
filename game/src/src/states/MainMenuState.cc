#include "states/MainMenuState.h"

MainMenuState::MainMenuState(RenderWindow* window) : State(window, States::MainMenu)
{
    begin();
}

States MainMenuState::tick(float delta)
{
    // TODO: This should be handled by InputManager later.

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
        return States::Exit;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter))
        return States::GamePlay;

    return state;
}

void MainMenuState::handleInput(const InputEvent& event) {}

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
        throw OpenFileException("assets/pixel.ttf");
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
