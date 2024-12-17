#include "states/LevelState.h"

LevelState::LevelState(RenderWindow* window) : State(window, States::Level), menu{window}
{
    initUI();
}

States LevelState::tick(float delta)
{
    (void)delta;
    menu.update();

    if (menu.isSelected())
    {
        string res{menu.getSelected()};
        if (res == "menu")
        {
            return States::Exit;
        }
        else
        {
            selectedLevel = res;
            return States::GamePlay;
        }
    }

    return state;
}

void LevelState::draw() const
{
    window->clear();
    menu.draw();
    window->display();
}

void LevelState::handleInput(const InputEvent& event)
{
    menu.handleInput(event);
}

string LevelState::getSelectedLevel()
{
    return selectedLevel;
}

void LevelState::initUI()
{
    menu.setTitle("Select level", 128, Vector2f(64, 32));

    vector<string> filenames;

    for (const auto& entry : std::filesystem::directory_iterator("levels/"))
    {
        filenames.push_back(entry.path().filename().string());
    }

    std::sort(filenames.begin(), filenames.end());

    for (const auto& filename : filenames)
    {
        string levelNum(1, filename[0]);
        menu.addMenuItem("Level " + levelNum, filename);
    }

    menu.addMenuItem("Menu", "menu");
    menu.layoutItems(Vector2f(64, 256), 100);
}

string LevelState::selectedLevel{};
