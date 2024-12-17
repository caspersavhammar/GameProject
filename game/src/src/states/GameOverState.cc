#include "states/GameOverState.h"

GameOverState::GameOverState(RenderWindow* window) : State(window, States::GameOver), menu{window}
{
    initUI();
}

States GameOverState::tick(float delta)
{
    (void)delta;
    menu.update();
    return menu.isSelected() ? menu.getSelected() : state;
}

void GameOverState::draw() const
{
    window->clear();
    menu.draw();
    window->display();
}

void GameOverState::handleInput(const InputEvent& event)
{
    menu.handleInput(event);
}

void GameOverState::initUI()
{
    menu.setTitle("Game Over", 128, Vector2f(64, 32));
    menu.addMenuItem("Restart", States::GamePlay);
    menu.addMenuItem("Main menu", States::MainMenu);
    menu.layoutItems(Vector2f(64, 256), 100);
}
