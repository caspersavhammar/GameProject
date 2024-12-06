#include "states/PauseState.h"

PauseState::PauseState(RenderWindow* window) : State(window, States::Pause)
{
    begin();
}

States PauseState::tick(float deltaTime)
{
    return state;
}

void PauseState::draw() const
{
    window->clear();
    window->display();
}

void PauseState::begin() {}

void PauseState::end() {}
