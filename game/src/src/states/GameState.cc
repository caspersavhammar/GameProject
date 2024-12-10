#include "states/GameState.h"

GameState::GameState(RenderWindow* window) : State(window, States::GamePlay), level{}, player{}, enemyManager{&player}
{
    world = level.loadLvl("1.level");
    begin();
}

States GameState::tick(float delta)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
        return States::Exit;

    player.tick(delta);
    enemyManager.tick(delta);

    return state;
}

void GameState::draw() const
{
    window->clear();

    for (auto const& tile : world.getWorld())
    {
        window->draw(tile.second);
    }

    for (auto const& enemy : enemyManager.benchedEnemies)
    {
        if (enemy->activeInTheField)
        {
            window->draw(*enemy);
        }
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
