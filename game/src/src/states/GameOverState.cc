#include "states/GameOverState.h"

GameOverState::GameOverState(RenderWindow* window) : State(window, States::GameOver)
{
    begin();
}

States GameOverState::tick(float delta)
{
    return state;
}

void GameOverState::draw() const
{
    window->clear();
    window->display();
}

void GameOverState::handleInput(const InputEvent& event) {}

void GameOverState::begin() {}

void GameOverState::end() {}
