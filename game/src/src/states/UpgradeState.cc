#include "states/UpgradeState.h"

UpgradeState::UpgradeState(RenderWindow* window, Player* player) : State(window, States::Upgrade), choice{}, player{player}
{
    begin();
}

States UpgradeState::tick(float delta)
{
    //Ta bort sen för att tvinga användaren att göra ett val
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
        return States::Exit;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num1))
        choice = 1;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num2))
        choice = 2;

    if (choice == 1)
    {
        player->upgradeSpeed();
        return States::Exit;
    }
    else if (choice == 2)
    {
        player->upgradeMaxHP();
        return States::Exit;
    }

    return state;
}

void UpgradeState::draw() const
{
    window->clear();
    
    window->draw(bg);
    
    window->display();
}

void UpgradeState::begin() 
{
    bg.setSize(Vector2f(WIDTH, HEIGHT));
    bg.setFillColor(Color::White);
}
void UpgradeState::handleInput(const InputEvent& event) {}

void UpgradeState::begin() {}

void UpgradeState::end() {}
