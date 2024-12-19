#pragma once

#include "states/State.h"
#include "ui/Menu.h"

/** @file MainMenuState.h
 *  @brief Initial game state showing main menu with play and exit options.
 */

/** @brief Main menu screen.  */
class MainMenuState : public State
{
public:
    /** @brief Constructor.
     *  @param window Pointer to main render window.
     */
    MainMenuState(RenderWindow* window);

    /** @brief Destructor. */
    ~MainMenuState() override = default;

    /** @brief Update main menu logic.
     *  @param delta Time since last update in seconds.
     *  @returns Enum indicating if state should change.
     */
    States tick(float delta) override;

    /** @brief Render main menu and options. */
    void draw() const override;

    /** @brief Handle input events for menu selection.
     *  @param event Input event to process.
     */
    void handleInput(const InputEvent& event) override;

private:
    /** @brief Initialize main menu resources and UI elements. */
    void initUI() override;

    Menu<States> menu;
};
