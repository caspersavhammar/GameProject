#pragma once

#include "InputEvents.h"
#include "managers/CollisionManager.h"
#include "managers/EnemyManager.h"
#include "player/Player.h"
#include "states/State.h"
#include "ui/ProgressBar.h"
#include "world/World.h"

/** @file GameState.h
 *  @brief Main gameplay state handling player, enemies, world and GUI elements.
 */

/** @brief Main game screen.  */
class GameState : public State
{
public:
    /** @brief Constructor.
     *  @param window Pointer to main render window.
     *  @param level String identifier for level to load.
     */
    GameState(RenderWindow* window, string const& level);

    /** @brief Destructor. */
    ~GameState() override;

    /** @brief Update game logic including player, enemies and world.
     *  @param delta Time since last update in seconds.
     *  @returns Enum indicating if state should change.
     */
    States tick(float delta) override;

    /** @brief Render game world, entities and GUI. */
    void draw() const override;

    /** @brief Handle input events for player control.
     *  @param event Input event to process.
     */
    void handleInput(const InputEvent& event) override;

    /** @brief Resize window by changing the view size. */
    void handleResize() override;

    /** @brief Get pointer to player object.
     *  @returns Pointer to current player instance.
     */
    Player* getPlayer() { return player; };

private:
    /** @brief Initialize game resources, world and GUI elements. */
    void initUI() override;

    /** @brief Initialize views for Game and GUI. */
    void initViews();

    /** @brief Update game logic.
     *  @param delta Time since last update in seconds.
     */
    void updateGame(float delta);

    /** @brief Update user interface.
     *  @param delta Time since last update in seconds.
     */
    void updateUI(float delta);

    /** @brief Render the game world tiles and background. */
    void drawWorld() const;

    /** @brief Render all game entities including player and enemies. */
    void drawEntities() const;

    /** @brief Render UI elements like health bars and text overlays. */
    void drawUI() const;

    /** @brief Draw debug visualization of collision boxes when enabled. */
    void drawCollidersDebug() const;

    /** @brief Move the gameView to follow player on the map. */
    void panToFollowPlayer(bool instant = false);

    View gameView;
    View guiView;

    World world;
    Player* player;
    EnemyManager enemyManager;

    bool paused{};

    // GUI
    Font textFont;
    ProgressBar xpBar;
    ProgressBar hpBar;

    // Upgrades
    int nextUpgrade{100};

    // FPS
    Text fpsCounter;
    float fpsUpdateTimer{};
};
