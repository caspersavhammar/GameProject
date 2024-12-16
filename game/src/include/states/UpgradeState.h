#pragma once
#include "player/Player.h"
#include "states/State.h"
#include "ui/Menu.h"

struct UpgradeType
{
    UpgradeType(UpgradeType::upgrade, int const percent, bool temporary) :
        Upgrade::upgrade, percent{percent}, temporary{temporary}
    {
    }
    enum Upgrade
    {
        HP,
        Speed,
        DashCooldown,

    } upgrade;
    int percent;
    bool temporary;
};

/** @file UpgradeState.h
 *  @brief Mid game state showing upgrades with three random options.
 */

/** @brief Upgrade screen.  */
class UpgradeState : public State
{
public:
    /** @brief Constructor.
     *  @param window Pointer to main render window.
     */
    UpgradeState(RenderWindow* window, Player* player);

    /** @brief Destructor. */
    ~UpgradeState() override = default;

    /** @brief Update upgrade logic.
     *  @param delta Time since last update in seconds.
     *  @returns Enum indicating if state should change.
     */
    States tick(float delta) override;

    /** @brief Render Upgrade screen with options. */
    void draw() const override;

    /** @brief Handle input events for upgrade selection.
     *  @param event Input event to process.
     */
    void handleInput(const InputEvent& event) override;

private:
    /** @brief Initialize Upgrade resources and UI elements. */
    void initUI() override;

    Menu<string> menu;
    Player* player;
};

// #pragma once
// #include "player/Player.h"
// #include "states/State.h"

// /** @file UpgradeState.h
//  *  @brief State for handling player upgrades and ability improvements.
//  */

// /** @brief Upgrade player screen. */
// class UpgradeState : public State
// {
// public:
//     /** @brief Constructor.
//      *  @param window Pointer to main render window.
//      *  @param player Pointer to player object to upgrade.
//      */
//     UpgradeState(RenderWindow* window, Player* player);

//     /** @brief Destructor. */
//     ~UpgradeState() override = default;

//     /** @brief Update upgrade menu logic.
//      *  @param delta Time since last update in seconds.
//      *  @returns Enum indicating if state should change.
//      */
//     States tick(float delta) override;

//     /** @brief Handle input events for upgrade selection.
//      *  @param event Input event to process.
//      */
//     void handleInput(const InputEvent& event) override;

//     /** @brief Render upgrade menu and options. */
//     void draw() const override;

// private:
//     /** @brief Initialize upgrade menu resources and UI elements. */
//     void initUI() override;

//     Font titleFont;
//     Font textFont;
//     Texture bgTexture;
//     Sprite background;
//     Text title{"Upgrades", titleFont};
//     vector<Text> upgrades;
//     int selectedItem{};
//     bool itemSelected{};
//     bool mouseClick{};
//     Vector2f mousePos{};
//     Player* player;
// };
