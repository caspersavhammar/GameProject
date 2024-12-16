#include "states/UpgradeState.h"

UpgradeState::UpgradeState(RenderWindow* window, Player* player) :
    State(window, States::MainMenu), menu{window}, player{player}
{
    initUI();
}

States UpgradeState::tick(float delta)
{
    menu.update();
    return menu.isSelected() ? menu.getSelected() : state;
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
    menu.setTitle("Main Menu", 128, Vector2f(64, 32));
    menu.addMenuItem("Upgrade 1", UpgradeType{Upgrade::HP, 5, false});
    menu.addMenuItem("Upgrade 2", "Upgrade 2");
    menu.layoutItems(Vector2f(64, 256), 100, true);
}

#include "states/UpgradeState.h"

// UpgradeState::UpgradeState(RenderWindow* window, Player* player) : State(window, States::Upgrade), player{player}
// {
//     initUI();
// }

// States UpgradeState::tick(float delta)
// {
//     if (selectedItem == 0 && itemSelected)
//     {
//         player->upgradeSpeed();
//         return States::Exit;
//     }
//     else if (selectedItem == 1 && itemSelected)
//     {
//         player->upgradeMaxHP();
//         return States::Exit;
//     }

//     for (auto& upgrade : upgrades)
//     {
//         upgrade.setFillColor(Color::White);

//         sf::Rect bbox{upgrade.getGlobalBounds()};
//         if (bbox.contains(mousePos) && mouseClick)
//         {
//             if (mousePos.x < WIDTH / 2)
//             {
//                 player->upgradeSpeed();
//             }
//             else
//             {
//                 player->upgradeMaxHP();
//             }
//             return States::Exit;
//         }
//     }

//     upgrades[selectedItem].setFillColor(Color::Red);

//     return state;
// }

// void UpgradeState::handleInput(const InputEvent& event)
// {
//     if (event.type == InputEvent::Left && selectedItem > 0)
//         --selectedItem;
//     if (event.type == InputEvent::Right && selectedItem < static_cast<int>(upgrades.size()) - 1)
//         ++selectedItem;
//     if (event.type == InputEvent::Enter)
//         itemSelected = true;
//     if (event.type == InputEvent::LClick)
//     {
//         mousePos = event.mousePos;
//         mouseClick = true;
//     }
// }
// void UpgradeState::draw() const
// {
//     window->clear();

//     window->draw(background);
//     window->draw(title);
//     for (auto upgrade : upgrades)
//     {
//         window->draw(upgrade);
//     }

//     window->display();
// }

// void UpgradeState::initUI()
// {
//     if (!titleFont.loadFromFile("assets/title.ttf"))
//         throw OpenFileException("assets/title.ttf");

//     if (!textFont.loadFromFile("assets/pixel.ttf"))
//         throw OpenFileException("assets/pixel.ttf");

//     if (!bgTexture.loadFromFile("assets/bg.png"))
//         throw OpenFileException("assets/bg.png");

//     // Set and scale BG to fill page
//     background.setTexture(bgTexture);
//     float scaleX = static_cast<float>(WIDTH) / bgTexture.getSize().x;
//     float scaleY = static_cast<float>(HEIGHT) / bgTexture.getSize().y;
//     background.setScale(scaleX, scaleY);

//     // Set title text
//     title.setFillColor(Color::White);
//     title.setCharacterSize(128);
//     title.setOrigin(title.getLocalBounds().width / 2, title.getLocalBounds().height / 2);
//     title.setPosition(WIDTH / 2, HEIGHT / 4);

//     upgrades.push_back(Text("Speed", textFont));
//     upgrades.push_back(Text("HP", textFont));

//     int x = WIDTH / (upgrades.size() + 1);
//     for (auto& upgrade : upgrades)
//     {
//         upgrade.setFillColor(Color::White);
//         upgrade.setPosition(x, HEIGHT / 2);
//         upgrade.setCharacterSize(80);
//         x += WIDTH / (upgrades.size() + 1);
//     }
// }
