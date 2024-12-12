#pragma once
#include "Common.h"
#include "GameOverState.h"
#include "GameState.h"
#include "LevelState.h"
#include "MainMenuState.h"
#include "PauseState.h"
#include "State.h"
#include "UpgradeState.h"
#include "managers/InputManager.h"

/** @file StateManager.h
 *  @brief State machine for the application and runs the main game loop.
 */

/** @brief State machine. */
class StateManager
{
public:
    /** @brief Constructor.
     * @param RenderWindow* Pointer to main render window.
     */
    StateManager(RenderWindow* window);

    /** @brief Destructor. */
    ~StateManager();

    /** @brief Main game loop.
     *  @returns Status code indicating program execution result.
     *  @details Pushes a new MainMenuState to the stack and starts the game loop. Gets current state, tick and draw the
     * state before sleeping and see if any state changes has occurred.
     */
    int run();

    /** @brief Limits frame rate to the one defined in Common.h.
     *  @param clock Clock used to meassure time since last tick.
     *  @param target Microseconds a tick should be to match FPS.
     */
    void limitFrameRate(Clock const& clock, Time const& target) const;

    /** @brief Checks if a state change has occured and switches to new state.
     *  @param result Enum of the resulting state from State tick function.
     *  @details If result does not match current state swich to a new one by either pushing och poping to the stack.
     */
    void handeStateChange(States const result);

    /** @brief Poll for new window event such as closed or resize. */
    void handleEvents() const;

    /** @brief Resize window by changing the view size. */
    void handleResize() const;

    /** @brief Sent new inputs from InputManager.h to the current state.
     *  @param inputManager InputManager responsible for capturing and creating events.
     */
    void handleInput(InputManager const& inputManager);

    /** @brief Push a new State* to the states stack.
     *  @param state The new State* to push.
     */
    void pushState(State* state);

    /** @brief Pop a state from the stack and delete it from memory. */
    void popState();

private:
    RenderWindow* window;
    std::stack<State*> states{};
    InputManager inputManager{};
};
