#include "states/GameState.h"

GameState::GameState(RenderWindow* window) : State(window, States::GamePlay), level{}
{
    world = level.loadLvl("1.level");
    begin();
}

States GameState::tick(float delta)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
        return States::Exit;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::U))
        return States::Upgrade;

    player.tick(delta);

    return state;
}

void GameState::draw() const
{
    window->clear();

    for (auto& tile : world.getWorld())
    {
        window->draw(tile.second);
    }

    window->draw(player);
    window->display();
}

void GameState::handleInput(const InputEvent& event)
{
    if (event.type == InputEvent::Move)
    {
        player.setDirection(event.direction);
    }
}

void GameState::begin() {}

void GameState::end() {}
