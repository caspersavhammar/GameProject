#include "states/UpgradeState.h"
#include "Common.h"

UpgradeState::UpgradeState(RenderWindow* window, Player* player) :
    State(window, States::Upgrade), menu{window}, player{player}
{
    initUI();
}

States UpgradeState::tick(float delta)
{
    (void)delta;

    menu.update();

    string selectedItem{menu.getSelected()};

    if (selectedItem == "Speed")
    {
        player->upgradeSpeed();
        return States::Exit;
    }
    else if (selectedItem == "MaxHP")
    {
        player->upgradeMaxHP();
        return States::Exit;
    }
    else if (selectedItem == "20 HP")
    {
        player->upgradeHP(20);
        return States::Exit;
    }

    return state;
}

void UpgradeState::draw() const
{
    window->clear();
    menu.draw();
    window->display();
}

void UpgradeState::handleInput(const InputEvent& event)
{
    menu.handleInput(event);
}

void UpgradeState::initUI()
{
    menu.setTitle("Upgrade", 128, Vector2f(WIDTH / 4 + 128, HEIGHT / 5));
    menu.addMenuItem("+10% Speed", "Speed");
    menu.addMenuItem("+10% MaxHP", "MaxHP");
    menu.addMenuItem("+Heal 20 HP", "20 HP");
    menu.layoutItems(Vector2f(WIDTH / 8, (HEIGHT * 3) / 5), 500, false);
}
