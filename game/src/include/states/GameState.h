#pragma once
#include "managers/EnemyManager.h"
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
    Player* getPlayer() { return &player; };

private:
    void begin() override;
    void end() override;

    string const level;
    LevelManager levelManager;
    World world;
    Player player;
    EnemyManager enemyManager;

    bool paused{};

    // GUI
    Font textFont;

    struct ProgressBar
    {
        RectangleShape background;
        RectangleShape bar;
        Text text;
    };

    ProgressBar xpBar;
    ProgressBar hpBar;

    CircleShape reloadIndicator;

    Text ammoText;
    Text weaponText;

    void initBar(ProgressBar& bar, Vector2f const& pos, Vector2f const& size, Color const& color);
    void setBarText(ProgressBar& bar, string const& text);
    void updateBar(ProgressBar& bar, string const& prefix, int current, int max);
    void drawBar(ProgressBar const& bar) const;
};
