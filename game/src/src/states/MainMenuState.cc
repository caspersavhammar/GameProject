#include "states/MainMenuState.h"

MainMenuState::MainMenuState(RenderWindow* window) : State(window, States::MainMenu)
{
    begin();
}

States MainMenuState::tick(float delta)
{
    for (auto& menuItem : menu)
    {
        menuItem.first.setFillColor(Color::White);
        sf::Rect bbox{menuItem.first.getGlobalBounds()};
        if (bbox.contains(mousePos) && mouseClick)
        {
            mouseClick = false;
            return menuItem.second;
        }
    }

    menu[selectedItem].first.setFillColor(Color::Red);

    if (itemSelected)
    {
        itemSelected = false;
        return menu[selectedItem].second;
    }

    return state;
}

void MainMenuState::handleInput(const InputEvent& event)
{
    if (event.type == InputEvent::Up && selectedItem > 0)
        --selectedItem;
    if (event.type == InputEvent::Down && selectedItem < static_cast<int>(menu.size()) - 1)
        ++selectedItem;
    if (event.type == InputEvent::Enter)
        itemSelected = true;
    if (event.type == InputEvent::LClick)
    {
        mousePos = event.mousePos;
        mouseClick = true;
    }
}

void MainMenuState::draw() const
{
    window->clear();
    window->draw(background);
    window->draw(title);

    for (auto const& menuItem : menu)
    {
        window->draw(menuItem.first);
    }

    window->display();
}

void MainMenuState::begin()
{
    if (!titleFont.loadFromFile("assets/title.ttf"))
        throw OpenFileException("assets/title.ttf");

    if (!textFont.loadFromFile("assets/pixel.ttf"))
        throw OpenFileException("assets/pixel.ttf");

    if (!bgTexture.loadFromFile("assets/bg.png"))
        throw OpenFileException("assets/bg.png");

    // Set and scale BG to fill page
    background.setTexture(bgTexture);
    float scaleX = static_cast<float>(WIDTH) / bgTexture.getSize().x;
    float scaleY = static_cast<float>(HEIGHT) / bgTexture.getSize().y;
    background.setScale(scaleX, scaleY);

    // Set title text
    title.setFillColor(Color::White);
    title.setCharacterSize(128);
    title.setPosition(64, 32);

    menu.push_back({Text("Start", textFont), States::Level});
    menu.push_back({Text("Exit", textFont), States::Exit});

    int y = 256;
    for (auto& menuItem : menu)
    {
        menuItem.first.setFillColor(Color::White);
        menuItem.first.setPosition(64, y);
        menuItem.first.setCharacterSize(80);
        y += 100;
    }
}

void MainMenuState::end() {}
