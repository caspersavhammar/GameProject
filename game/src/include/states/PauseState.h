#pragma once
#include "states/State.h"

class PauseState : public State
{
public:
    PauseState(RenderWindow* window);
    ~PauseState() override = default;

    States tick(float delta) override;
    void draw() const override;
    void handleInput(const InputEvent& event) override;

protected:
    void begin() override;
    void end() override;

private:
    bool resume{};

    Font titleFont;
    Font textFont;

    Texture bgTexture;
    Sprite background;

    Text title{"Paused", titleFont};
    vector<pair<Text, States>> menu;

    int selectedItem{};
    bool itemSelected{};
    bool mouseClick{};
    Vector2f mousePos{};
};
