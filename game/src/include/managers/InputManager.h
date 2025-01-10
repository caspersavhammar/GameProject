#pragma once

#include "Common.h"
#include "InputEvents.h"
#include "player/Player.h"
#include "states/State.h"

class InputManager
/** @file InputManager.h
 *  @brief Manages and processes all game input events from keyboard and mouse.
 */

/** @brief Manages all game inputs from keyboard + mouse. */
{
public:
    /** @brief Constructor initializing input maps. */
    InputManager();

    /** @brief Process input events for current frame.
     *  @param window Pointer to main render window for mouse position.
     */
    bool tick(RenderWindow* window);

    /** @brief Get vector of current frame's input events.
     *  @returns Const reference to events vector.
     */
    const vector<InputEvent>& getEvents() const { return events; }

private:
    /** @brief Process keyboard input states. */
    void handleKeyboardInput();

    /** @brief Process mouse input states.
     *  @param window Pointer to main render window for mouse position.
     */
    void handleMouseInput(RenderWindow* window);

    vector<InputEvent> events;
    map<InputEvent::Type, bool> pressed;
    map<InputEvent::Type, bool> justPressed;
    Vector2f moveDir;
    Vector2f mousePos;
};
