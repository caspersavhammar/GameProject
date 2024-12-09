#pragma once
#include "states/State.h"

class MainMenuState : public State
{
public:
    MainMenuState(RenderWindow* window);
    ~MainMenuState() override = default;

    States tick(float delta) override;
    void draw() const override;
    void handleInput(const InputEvent& event) override;

protected:
    void begin() override;
    void end() override;

private:
    Font titleFont;
    Font textFont;

    Texture bgTexture;
    Sprite background;

    Text title{TITLE, titleFont};
    vector<pair<Text, States>> menu;

    int selectedItem{};
    bool itemSelected{};
    bool mouseClick{};
    Vector2f mousePos{};
};
