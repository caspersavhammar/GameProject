#pragma once
#include "player/Player.h"
#include "states/State.h"
#include "world/LevelManager.h"

class GameState : public State
{
public:
    GameState(RenderWindow* window, string const& level);
    ~GameState() override = default;

    States tick(float delta) override;
    void draw() const override;
    void handleInput(const InputEvent& event) override;
    Player* getPlayer() {return &player;};

private:
    void begin() override;
    void end() override;
    void initText(Text& text);

    string const level;
    LevelManager levelManager;
    World world;
    Player player;

    // GUI
    Font textFont;

    unsigned const int PADDING{40};
    unsigned const int BAR_WIDTH{320};
    unsigned const int BAR_HEIGHT{32};

    RectangleShape hpBar;
    RectangleShape hpBarBackground;

    RectangleShape xpBar;
    RectangleShape xpBarBackground;

    CircleShape reloadIndicator;

    Text hpText;
    Text xpText;
    Text ammoText;
    Text weaponText;
};
