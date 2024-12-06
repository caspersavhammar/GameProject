#include "states/GameState.h"

GameState::GameState(RenderWindow* window) : State(window, States::GamePlay), levelManager{}
{
    world = levelManager.loadLvl("level1.txt"); // initieras på fel sätt. Osäker på hur man ska göra
    begin();
}

States GameState::tick(float deltaTime)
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
    std::cout << "början" << std::endl;
    for (auto& tile : world.getWorld())
    {
        std::cout << tile.second.getPosition().x << " " << tile.second.getPosition().y << std::endl;
        window->draw(tile.second);
    }
    std::cout << "slut" << std::endl;
    window->draw(sprite);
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
    sprite.setPosition(100, 100);
    tmp.loadFromFile("assets/wall.png");
    sprite.setTexture(tmp);
}

void GameState::end() {}
