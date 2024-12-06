#include "states/GameOverState.h"

GameOverState::GameOverState(RenderWindow* window) : State(window, States::GameOver)
{
    begin();
}

States GameOverState::tick(float deltaTime)
{
    return state;
}

void GameOverState::draw() const
{
    window->clear();
    window->display();
}

void GameOverState::begin() {}

void GameOverState::end() {}
