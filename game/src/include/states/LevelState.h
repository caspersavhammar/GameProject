#pragma once
#include "states/State.h"
#include <filesystem>
#include <algorithm>

class LevelState : public State
{
public:
    LevelState(RenderWindow* window);
    ~LevelState() override = default;

    States tick(float delta) override;
    void handleInput(const InputEvent& event) override;
    void draw() const override;
    static string getSelectedLevel();

protected:
    void begin() override;
    void end() override;

private:
    Font titleFont;
    Font textFont;

    Texture bgTexture;
    Sprite background;

    Text title{"Select Level", titleFont};
    vector<pair<Text, string>> levels;

    static string selectedLevel;
    int selectedItem{};
    bool itemSelected{};
    bool mouseClick{};
    Vector2f mousePos{};
};
