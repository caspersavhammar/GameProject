#pragma once
#include "states/State.h"

/** @file PauseState.h
 *  @brief State shown when game is paused, providing menu options to resume or exit.
 */

/** @brief Pause screen. */
class PauseState : public State
{
public:
    /** @brief Constructor.
     *  @param window Pointer to main render window.
     */
    PauseState(RenderWindow* window);

    /** @brief Destructor. */
    ~PauseState() override = default;

    /** @brief Update pause menu logic.
     *  @param delta Time since last update in seconds.
     *  @returns Enum indicating if state should change.
     */
    States tick(float delta) override;

    /** @brief Render pause menu and options. */
    void draw() const override;

    /** @brief Handle input events for pause menu selection.
     *  @param event Input event to process.
     */
    void handleInput(const InputEvent& event) override;

private:
    /** @brief Initialize pause menu resources and UI elements. */
    void begin() override;

    /** @brief Cleanup pause menu resources. */
    void end() override;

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
