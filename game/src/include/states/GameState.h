#pragma once
#include "managers/EnemyManager.h"
#include "player/Player.h"
#include "states/State.h"
#include "world/LevelManager.h"

class GameState : public State
{
public:
    GameState(RenderWindow* window);
    ~GameState() override = default;

    States tick(float delta) override;
    void draw() const override;
    void handleInput(const InputEvent& event) override;

protected:
    void begin() override;
    void end() override;

private:
    LevelManager level;
    World world;
    Player player;
    EnemyManager enemyManager;
};
