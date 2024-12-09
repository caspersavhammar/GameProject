#pragma once
#include "states/State.h"
#include "player/Player.h"

class UpgradeState : public State
{
public:
    UpgradeState(RenderWindow* window, Player* player);
    ~UpgradeState() override = default;

    States tick(float delta) override;
    void draw() const override;
    void handleInput(const InputEvent& event) override;


private:
    void begin() override; 
    void end() override;


    Font titleFont;
    Font textFont;

    Texture bgTexture;
    Sprite background;

    Text title{"Upgrades", titleFont};
    vector<Text> upgrades;

    sf::RectangleShape bg;
    int selectedItem{};
    bool itemSelected{};
    bool mouseClick{};
    Vector2f mousePos{};
    Player* player;

};