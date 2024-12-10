#include "states/GameState.h"

GameState::GameState(RenderWindow* window, string const& level) : State(window, States::GamePlay), level{level}
{
    world = levelManager.loadLvl(level);
    begin();
}

States GameState::tick(float delta)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
        return States::Exit;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::U))
        return States::Upgrade;

    player.tick(delta);

    return state;
}

void GameState::draw() const
{
    window->clear();

    for (auto& tile : world.getWorld())
    {
        window->draw(tile.second);
    }

    window->draw(player);

    window->draw(hpBarBackground);
    window->draw(hpBar);
    window->draw(xpBarBackground);
    window->draw(xpBar);

    window->draw(hpText);
    window->draw(xpText);
    window->draw(ammoText);
    window->draw(weaponText);

    window->display();
}

void GameState::handleInput(const InputEvent& event)
{
    if (event.type == InputEvent::Move)
    {
        player.setDirection(event.direction);
    }
}

void GameState::begin()
{
    if (!textFont.loadFromFile("assets/pixel.ttf"))
        throw OpenFileException("assets/pixel.ttf");

    initText(hpText);
    hpText.setString("HP");
    hpText.setPosition(PADDING, HEIGHT - PADDING - BAR_HEIGHT);

    initText(xpText);
    initText(ammoText);
    initText(weaponText);

    xpBarBackground.setSize(Vector2f{WIDTH - PADDING * 2, BAR_HEIGHT});
    xpBarBackground.setPosition(PADDING, PADDING);
    xpBarBackground.setFillColor(Color(0, 0, 255, 75));
    xpBar.setSize(Vector2f{1234, BAR_HEIGHT});
    xpBar.setPosition(PADDING, PADDING);
    xpBar.setFillColor(Color::Blue);

    hpBarBackground.setSize(Vector2f{BAR_WIDTH, BAR_HEIGHT});
    hpBarBackground.setPosition(PADDING, HEIGHT - PADDING - BAR_HEIGHT);
    hpBarBackground.setFillColor(Color(255, 0, 0, 75));
    hpBar.setSize(Vector2f{BAR_WIDTH, BAR_HEIGHT});
    hpBar.setPosition(PADDING, HEIGHT - PADDING - BAR_HEIGHT);
    hpBar.setFillColor(Color::Red);
}

void GameState::end() {}

void GameState::initText(Text& text)
{
    text.setFont(textFont);
    text.setCharacterSize(BAR_HEIGHT);
    sf::Rect box{text.getLocalBounds()};
    text.setOrigin(box.width / 2, box.height / 2);
}
