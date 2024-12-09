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

    sf::RectangleShape bg;
    int choice;
    Player* player;

};