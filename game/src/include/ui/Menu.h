#pragma once

#include "Common.h"
#include "InputEvents.h"
#include "managers/AssetManager.h"
#include "states/State.h"

template <typename T>

class Menu
/** @file Menu.h
 *  @brief template for making menu / interactive gui.
 */

/** @brief menu class for making menu / interactive gui. */
{
public:
    Menu(RenderWindow* window);
    ~Menu() = default;

    void draw() const;
    void handleInput(InputEvent const& event);
    void addMenuItem(string const& text, T dest);
    void update();

    bool isSelected() const { return itemSelected; };
    T getSelected();

    void setTitle(string const& text, float size, Vector2f position);
    void layoutItems(Vector2f startPos, float spacing, bool ySpace = true, int fontSize = 80);

protected:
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
