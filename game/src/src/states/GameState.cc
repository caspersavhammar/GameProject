#include "states/GameState.h"

GameState::GameState(RenderWindow* window) : State(window, States::GamePlay), levelManager{}
{
    world = levelManager.loadLvl("1.level");
    begin();
}

States GameState::tick(float delta)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
        return States::Exit;

    player.receiveInput(Vector2f{-1, -1}, false, false, false);
    playerShape.setPosition(player.getPlayerPos());

    return state;
}

void GameState::draw() const
{
    window->clear();
    window->draw(bg);

    for (auto& tile : world.getWorld())
    {
        window->draw(tile.second);
    }

    window->draw(playerShape);
    window->display();
}

void GameState::begin()
{
    bg.setSize(Vector2f(WIDTH, HEIGHT));
    bg.setFillColor(Color::White);
    playerShape.setRadius(32);
    playerShape.setFillColor(Color::Red);
    playerShape.setOrigin(32, 32);
}

void GameState::end() {}
