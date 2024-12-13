#include "states/LevelState.h"

LevelState::LevelState(RenderWindow* window) : State(window, States::Level)
{
    begin();
}

States LevelState::tick(float delta)
{
    for (auto& level : levels)
    {
        level.first.setFillColor(Color::White);
        sf::Rect bbox{level.first.getGlobalBounds()};
        if (bbox.contains(mousePos) && mouseClick)
        {
            mouseClick = false;
            selectedLevel = level.second;
            if (selectedLevel == "back")
                return States::Exit;
            return States::GamePlay;
        }
    }

    levels[selectedItem].first.setFillColor(Color::Red);

    if (itemSelected)
    {
        itemSelected = false;

        if (selectedItem == static_cast<int>(levels.size()) - 1)
            return States::Exit;

        selectedLevel = levels[selectedItem].second;
        return States::GamePlay;
    }

    return state;
}

void LevelState::handleInput(const InputEvent& event)
{
    if (event.type == InputEvent::Up && selectedItem > 0)
        --selectedItem;
    if (event.type == InputEvent::Down && selectedItem < static_cast<int>(levels.size()) - 1)
        ++selectedItem;
    if (event.type == InputEvent::Enter)
        itemSelected = true;
    if (event.type == InputEvent::LClick)
    {
        mousePos = event.mousePos;
        mouseClick = true;
    }
}

void LevelState::draw() const
{
    window->clear();
    window->draw(background);
    window->draw(title);
    for (auto level : levels)
    {
        window->draw(level.first);
    }
    window->display();
}

string LevelState::getSelectedLevel()
{
    return selectedLevel;
}

void LevelState::begin()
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

    // Läser in filer från levels/ och
    for (const auto& entry : std::filesystem::directory_iterator("levels/"))
    {
        string level{"Level "};
        level += entry.path().filename().string()[0];
        levels.push_back({Text(level, textFont), entry.path().filename().string()});
    }

    // sorterar dem i rätt ordning
    std::sort(levels.begin(), levels.end(), [](pair<Text, string> const a, pair<Text, string> const b)
    {
        return a.second[0] < b.second[0];
    });

    // Go back knapp
    levels.push_back({Text("Back", textFont), "back"});

    int y = 256;
    for (auto& level : levels)
    {
        level.first.setFillColor(Color::White);
        level.first.setPosition(64, y);
        level.first.setCharacterSize(80);
        y += 100;
    }
}

void LevelState::end() {}

string LevelState::selectedLevel{};
