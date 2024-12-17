#include "states/PauseState.h"

PauseState::PauseState(RenderWindow* window) : State(window, States::Pause), menu{window}
{
    initUI();
}

States PauseState::tick(float delta)
{
    (void)delta;
    menu.update();
    return menu.isSelected() ? menu.getSelected() : state;
}

void PauseState::draw() const
{
    window->clear();
    menu.draw();
    window->display();
}

void PauseState::handleInput(const InputEvent& event)
{
    menu.handleInput(event);
}

void PauseState::initUI()
{
    menu.setTitle("Paused", 128, Vector2f(64, 32));
    menu.addMenuItem("Resume", States::Exit);
    menu.addMenuItem("Main menu", States::MainMenu);
    menu.layoutItems(Vector2f(64, 256), 100);
}
