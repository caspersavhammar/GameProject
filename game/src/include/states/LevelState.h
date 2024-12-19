#pragma once

#include "states/State.h"
#include "ui/Menu.h"
#include <algorithm>
#include <filesystem>

/** @file LevelState.h
 *  @brief State for level selection menu.
 */

/** @brief Select level screen. */
class LevelState : public State
{
public:
    /** @brief Constructor.
     *  @param window Pointer to main render window.
     */
    LevelState(RenderWindow* window);

    /** @brief Destructor. */
    ~LevelState() override = default;

    /** @brief Update level selection logic.
     *  @param delta Time since last update in seconds.
     *  @returns Enum indicating if state should change.
     */
    States tick(float delta) override;

    /** @brief Handle input events for level selection.
     *  @param event Input event to process.
     */
    void handleInput(const InputEvent& event) override;

    /** @brief Render level selection menu. */
    void draw() const override;

    /** @brief Get currently selected level.
     *  @returns String identifier of selected level.
     */
    static string getSelectedLevel();

private:
    /** @brief Initialize level selection resources and UI elements. */
    void initUI() override;

    Menu<string> menu;
    static string selectedLevel;
};
