#pragma once

#include "Common.h"
#include "InputEvents.h"
#include "managers/AssetManager.h"
#include "states/State.h"

/** @file Menu.h
 *  @brief Generic menu class.
 */

/** @brief Generic menu class for creating interactive menus.
 *  @tparam T The type representing menu item destinations/values.
 */
template <typename T> class Menu
{
public:
    /** @brief Constructor initializes menu with render window.
     *  @param window Pointer to render window.
     */
    Menu(RenderWindow* window);

    /** @brief Draw menu to window. */
    void draw() const;

    /** @brief Process input events.
     *  @param event Input event to handle.
     */
    void handleInput(InputEvent const& event);

    /** @brief Add new item to menu.
     *  @param text Display text for item.
     *  @param dest Value/destination for item.
     */
    void addMenuItem(string const& text, T dest);

    /** @brief Update menu state. */
    void update();

    /** @brief Check if item is selected.
     *  @returns True if item selected.
     */
    bool isSelected() const { return itemSelected; };

    /** @brief Get selected menu item value.
     *  @returns Selected item's value.
     */
    T getSelected();

    /** @brief Set menu title properties.
     *  @param text Title text.
     *  @param size Font size.
     *  @param position Title position.
     */
    void setTitle(string const& text, float size, Vector2f position);

    /** @brief Layout menu items with spacing.
     *  @param startPos Starting position.
     *  @param spacing Space between items.
     *  @param ySpace Use vertical spacing.
     *  @param fontSize Size of font.
     */
    void layoutItems(Vector2f startPos, float spacing, bool ySpace = true, int fontSize = 80);

protected:
    /** @brief Initialize UI elements.
     *  @param bg Background texture path.
     *  @param titleFontPath Title font path.
     *  @param textFontPath Text font path.
     */
    void initUI(string const& bg, string const& titleFontPath, string const& textFontPath);

private:
    RenderWindow* window;
    vector<pair<Text, T>> menuItems;

    int selectedItem{};
    bool itemSelected{};
    bool mouseClick{};
    Vector2f mousePos{};

    Sprite background;
    Texture bgTexture;
    Font titleFont;
    Font textFont;
    Text title;
};
