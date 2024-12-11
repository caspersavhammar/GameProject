#pragma once
#include "player/Player.h"
#include "states/State.h"

/** @file UpgradeState.h
 *  @brief State for handling player upgrades and ability improvements.
 */

/** @brief Upgrade player screen. */
class UpgradeState : public State
{
public:
    /** @brief Constructor.
     *  @param window Pointer to main render window.
     *  @param player Pointer to player object to upgrade.
     */
    UpgradeState(RenderWindow* window, Player* player);

    /** @brief Destructor. */
    ~UpgradeState() override = default;

    /** @brief Update upgrade menu logic.
     *  @param delta Time since last update in seconds.
     *  @returns Enum indicating if state should change.
     */
    States tick(float delta) override;

    /** @brief Handle input events for upgrade selection.
     *  @param event Input event to process.
     */
    void handleInput(const InputEvent& event) override;

    /** @brief Render upgrade menu and options. */
    void draw() const override;

private:
    /** @brief Initialize upgrade menu resources and UI elements. */
    void begin() override;

    /** @brief Cleanup upgrade menu resources. */
    void end() override;

    Font titleFont;
    Font textFont;
    Texture bgTexture;
    Sprite background;
    Text title{"Upgrades", titleFont};
    vector<Text> upgrades;
    sf::RectangleShape bg;
    int selectedItem{};
    bool itemSelected{};
    bool mouseClick{};
    Vector2f mousePos{};
    Player* player;
};
