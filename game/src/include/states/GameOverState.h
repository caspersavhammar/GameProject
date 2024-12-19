#pragma once

#include "Common.h"
#include "player/Player.h"
#include "states/State.h"
#include "ui/Menu.h"

/** @file GameOverState.h
 *  @brief State shown when player dies, allowing restart or exit.
 */

/** @brief Game Over screen.  */
class GameOverState : public State
{
public:
    /** @brief Constructor.
     *  @param window Pointer to main render window.
     */
    GameOverState(RenderWindow* window, int const XP);

    /** @brief Destructor. */
    ~GameOverState() override = default;

    /** @brief Update game over screen logic.
     *  @param delta Time since last update in seconds.
     *  @returns Enum indicating if state should change.
     */
    States tick(float delta) override;

    /** @brief Render game over screen. */
    void draw() const override;

    /** @brief Handle input events for game over options.
     *  @param event Input event to process.
     */
    void handleInput(const InputEvent& event) override;

private:
    /** @brief Initialize game over screen resources. */
    void initUI() override;

    Menu<States> menu;

    Font XPFont;
    int XP;
    Text XPText{"You got " + std::to_string(XP) + " XP ", XPFont};
};
