#include "states/GameOverState.h"
#include "Common.h"
#include "player/Player.h"

GameOverState::GameOverState(RenderWindow* window, int const XP) : State(window, States::GameOver), menu{window}, XP{XP}
{
    Player::resetXP();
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
    window->draw(XPText);
    window->display();
}

void GameOverState::handleInput(const InputEvent& event)
{
    menu.handleInput(event);
}

void GameOverState::initUI()
{
    if (!XPFont.loadFromFile("assets/title.ttf"))
        throw OpenFileException("assets/title.ttf");

    XPText.setFillColor(Color::White);
    XPText.setCharacterSize(128);
    XPText.setOrigin(XPText.getLocalBounds().width / 2, XPText.getLocalBounds().height / 2);
    XPText.setPosition(WIDTH / 2, HEIGHT / 3);

    menu.setTitle("Game Over", 128, Vector2f(WIDTH / 4, HEIGHT / 5));
    menu.addMenuItem("Restart", States::GamePlay);
    menu.addMenuItem("Main menu", States::MainMenu);
    menu.layoutItems(Vector2f(WIDTH / 4, (HEIGHT * 3) / 5), 500, false);
}
