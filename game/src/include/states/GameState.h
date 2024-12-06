#pragma once
#include "player/Player.h"
#include "states/State.h"
#include "world/LevelManager.h"

class GameState : public State
{
public:
    GameState(RenderWindow* window);
    ~GameState() override = default;

    States tick(float deltaTime) override;
    void draw() const override;

protected:
    void begin() override;
    void end() override;

private:
    sf::RectangleShape bg;
    Player player;
    sf::CircleShape playerShape;
    LevelManager levelManager;
    World world;
    sf::Sprite sprite;
    sf::Texture tmp; 
};
