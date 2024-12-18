#include "states/MainMenuState.h"
#include "player/Player.h"

MainMenuState::MainMenuState(RenderWindow* window) : State(window, States::MainMenu), menu{window}
{
    Player::resetXP();
    initUI();
}

States MainMenuState::tick(float delta)
{
    (void)delta;
    menu.update();
    return menu.isSelected() ? menu.getSelected() : state;
}

void MainMenuState::draw() const
{
    window->clear();
    menu.draw();
    window->display();
}

void MainMenuState::handleInput(const InputEvent& event)
{
    menu.handleInput(event);
}

void MainMenuState::initUI()
{
    menu.setTitle("Main Menu", 128, Vector2f(64, 32));
    menu.addMenuItem("Start", States::Level);
    menu.addMenuItem("Exit", States::Exit);
    menu.layoutItems(Vector2f(64, 256), 100);
}
