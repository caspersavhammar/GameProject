#pragma once
#include "managers/EnemyManager.h"
#include "player/Player.h"
#include "states/State.h"
#include "world/LevelManager.h"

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
    ~GameState() override = default;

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
    Player* getPlayer() { return &player; };

private:
    /** @brief Initialize game resources, world and GUI elements. */
    void begin() override;

    /** @brief Cleanup game resources. */
    void end() override;

    View gameView;
    View guiView;

    string const level;
    LevelManager levelManager;
    World world;
    Player player;
    EnemyManager enemyManager;

    bool paused{};

    // GUI
    Font textFont;

    struct ProgressBar
    {
        RectangleShape background;
        RectangleShape bar;
        Text text;
    };

    ProgressBar xpBar;
    ProgressBar hpBar;

    CircleShape reloadIndicator;

    Text ammoText;
    Text weaponText;

    Text fpsCounter;
    float fpsUpdateTimer{};

    /** @brief Initialize a progress bar with given properties.
     *  @param bar Progress bar to initialize.
     *  @param pos Position of the bar.
     *  @param size Size of the bar.
     *  @param color Color of the bar.
     */
    void initBar(ProgressBar& bar, Vector2f const& pos, Vector2f const& size, Color const& color);

    /** @brief Set text content for progress bar.
     *  @param bar Progress bar to update.
     *  @param text New text to display.
     */
    void setBarText(ProgressBar& bar, string const& text);

    /** @brief Update progress bar values and display.
     *  @param bar Progress bar to update.
     *  @param prefix Text prefix for the bar.
     *  @param current Current value.
     *  @param max Maximum value.
     */
    void updateBar(ProgressBar& bar, string const& prefix, int current, int max);

    /** @brief Render a progress bar.
     *  @param bar Progress bar to draw.
     */
    void drawBar(ProgressBar const& bar) const;

    /** @brief Move the gameView to follow player on the map. */
    void panToFollowPlayer();
};
