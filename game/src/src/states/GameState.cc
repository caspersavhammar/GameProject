#include "states/GameState.h"

GameState::GameState(RenderWindow* window) : State(window, States::GamePlay)
{
    begin();
}

States GameState::tick(float deltaTime)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
        return States::Exit;

    return state;
}

void GameState::draw() const
{
    window->clear();
    window->draw(bg);
    window->display();
}

void GameState::begin()
{
    bg.setSize(Vector2f(WIDTH, HEIGHT));
    bg.setFillColor(Color::White);
}

void GameState::end() {}
