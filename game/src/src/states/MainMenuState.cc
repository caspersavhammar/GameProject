#include "states/MainMenuState.h"

MainMenuState::MainMenuState(sf::RenderWindow* window) : State(window) {}

States MainMenuState::tick(float deltaTime)
{
    return States::MainMenu;
}

void MainMenuState::draw() const {}

void MainMenuState::begin() {}

void MainMenuState::end() {}
