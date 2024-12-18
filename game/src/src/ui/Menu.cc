#include "ui/Menu.h"
#include "InputEvents.h"

template <typename T> Menu<T>::Menu(RenderWindow* window) : window{window}
{
    initUI("assets/bg.png", "assets/title.ttf", "assets/pixel.ttf");
}

template <typename T> void Menu<T>::draw() const
{
    window->draw(background);
    window->draw(title);
    for (auto const& menuItem : menuItems)
    {
        window->draw(menuItem.first);
    }
}

template <typename T> void Menu<T>::handleInput(const InputEvent& event)
{
    if ((event.type == InputEvent::Up || event.type == InputEvent::Left) && selectedItem > 0)
        --selectedItem;
    if ((event.type == InputEvent::Down || event.type == InputEvent::Right) &&
        selectedItem < static_cast<int>(menuItems.size()) - 1)
        ++selectedItem;
    if (event.type == InputEvent::Enter)
        itemSelected = true;
    if (event.type == InputEvent::LClick)
    {
        mousePos = event.mousePos;
        mouseClick = true;
    }
}

template <typename T> void Menu<T>::addMenuItem(string const& text, T dest)
{
    Text menuText(text, textFont);
    menuItems.push_back({menuText, dest});
}

template <typename T> void Menu<T>::update()
{
    for (auto& menuItem : menuItems)
    {
        menuItem.first.setFillColor(Color::White);
        sf::Rect bbox{menuItem.first.getGlobalBounds()};
        if (bbox.contains(mousePos) && mouseClick)
        {
            // https://stackoverflow.com/questions/8159082/get-the-index-of-a-stdvector-element-given-its-address
            // TODO: Solve this using STL library.
            selectedItem = &menuItem - &menuItems[0];
            itemSelected = true;
            mouseClick = false;
        }
    }

    menuItems[selectedItem].first.setFillColor(Color::Red);
}

template <typename T> T Menu<T>::getSelected()
{
    if (itemSelected)
    {
        itemSelected = false;
        return menuItems[selectedItem].second;
    }

    return T{};
}

template <typename T> void Menu<T>::initUI(const string& bg, const string& titleFontPath, const string& textFontPath)
{
    if (!titleFont.loadFromFile(titleFontPath))
        throw OpenFileException(titleFontPath);
    if (!textFont.loadFromFile(textFontPath))
        throw OpenFileException(textFontPath);
    if (!bgTexture.loadFromFile(bg))
        throw OpenFileException(bg);

    background.setTexture(bgTexture);
    float scaleX = static_cast<float>(WIDTH) / bgTexture.getSize().x;
    float scaleY = static_cast<float>(HEIGHT) / bgTexture.getSize().y;
    background.setScale(scaleX, scaleY);
}

template <typename T> void Menu<T>::setTitle(const string& text, float size, Vector2f position)
{
    title.setString(text);
    title.setFont(titleFont);
    title.setFillColor(Color::White);
    title.setCharacterSize(size);
    title.setPosition(position);
}

template <typename T> void Menu<T>::layoutItems(Vector2f startPos, float spacing, bool ySpace, int fontSize)
{
    Vector2f pos = startPos;
    for (auto& item : menuItems)
    {
        item.first.setCharacterSize(fontSize);
        item.first.setPosition(pos);
        if (ySpace)
            pos.y += spacing;
        else
            pos.x += spacing;
    }
}

template class Menu<States>;
template class Menu<string>;
