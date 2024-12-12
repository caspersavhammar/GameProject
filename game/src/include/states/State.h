#pragma once

#include "Common.h"
#include "InputEvents.h"

/** @file State.h
 *  @brief Abstract base class for all game states in the state machine.
 */

enum States
{
    MainMenu,
    Level,
    GamePlay,
    Pause,
    Upgrade,
    GameOver,
    Exit,
};

/** @brief Abstract base class for all game states. */
class State
{
public:
    /** @brief Constructor.
     *  @param window Pointer to main render window.
     *  @param state Enum representing the type of state.
     */
    State(RenderWindow* window, States state);

    /** @brief Virtual destructor. */
    virtual ~State();

    /** @brief Update state logic.
     *  @param delta Time since last update in seconds.
     *  @returns Enum indicating if state should change.
     */
    virtual States tick(float delta) = 0;

    /** @brief Render state to window. */
    virtual void draw() const = 0;

    /** @brief Handle input events.
     *  @param event Input event to process.
     */
    virtual void handleInput(const InputEvent& event) = 0;

    /** @brief Resize window by changing the view size. */
    virtual void handleResize();

    /** @brief Get current state type.
     *  @returns States enum of current state.
     */
    States getState() const { return state; };

protected:
    RenderWindow* window;
    States const state;

    /** @brief Initialize state resources. Called when state becomes active. */
    virtual void begin() = 0;

    /** @brief Cleanup state resources. Called when state is removed. */
    virtual void end() = 0;
};
