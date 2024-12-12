#include "states/GameState.h"
#include "InputEvents.h"
#include "managers/CollisionManager.h"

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

    CollisionManager::getInstance().update(delta);

    CollisionManager::getInstance().update(delta);

    player.tick(delta);

    return state;
}

void GameState::draw() const
{
    window->clear();

    for (auto const& tile : world.getWorld())
    {
        window->draw(tile.second);
    }

    for (Entity* e : CollisionManager::getInstance().getEntities())
    {
        window->draw(*e);
    }
    for (Entity* e : CollisionManager::getInstance().getEntities())
    {
        window->draw(*e);
    }

    window->draw(player);

    drawBar(xpBar);
    drawBar(hpBar);

    window->draw(ammoText);
    window->draw(weaponText);
    // window->draw(reloadIndicator);

    window->display();
}

void GameState::handleInput(const InputEvent& event)
{
    if (event.type == InputEvent::Move)
    {
        player.setDirection(event.direction);
    }

    if (event.type == InputEvent::Attack)
    {
        player.attack(true, event.mousePos);
    }
    if (event.type == InputEvent::Shoot)
    {
        player.attack(false, event.mousePos);
        // paused = true;
        if (event.type == InputEvent::Attack)
        {
            player.attack(true, event.mousePos);
        }
        if (event.type == InputEvent::Shoot)
        {
            player.attack(false, event.mousePos);
        }
    }
}

void GameState::begin()
{
    if (!textFont.loadFromFile("assets/pixel.ttf"))
        throw OpenFileException("assets/pixel.ttf");

    unsigned int const height{48};

    initBar(xpBar, Vector2f{PADDING, PADDING}, Vector2f{WIDTH - 2 * PADDING, height}, Color(56, 131, 207));
    updateBar(xpBar, "XP", 100, 1000);

    initBar(hpBar, Vector2f{PADDING, HEIGHT - PADDING - height}, Vector2f{300, height}, Color(207, 71, 56));
    updateBar(hpBar, "HP", 50, 100);
}

void GameState::end() {}

void GameState::initBar(ProgressBar& bar, Vector2f const& pos, Vector2f const& size, Color const& color)
{
    bar.background.setSize(size);
    bar.background.setPosition(pos);
    bar.background.setFillColor(Color(color.r, color.g, color.b, 100));

    bar.bar.setSize(size);
    bar.bar.setPosition(pos);
    bar.bar.setFillColor(color);

    bar.text.setFont(textFont);
    bar.text.setCharacterSize(size.y);
}

void GameState::setBarText(ProgressBar& bar, string const& text)
{
    bar.text.setString(text);

    sf::FloatRect bounds = bar.text.getLocalBounds();
    Vector2f pos = bar.background.getPosition();
    Vector2f size = bar.background.getSize();

    bar.text.setOrigin(bounds.width / 2, bounds.height / 2);
    bar.text.setPosition(pos.x + (size.x / 2), pos.y + (size.y / 2) - bounds.top);
}

void GameState::updateBar(ProgressBar& bar, string const& prefix, int current, int max)
{
    float percentage{std::clamp(static_cast<float>(current) / max, 0.f, 100.f)};
    Vector2f size = bar.background.getSize();
    bar.bar.setSize(Vector2f{size.x * percentage, size.y});

    string text{prefix + " " + std::to_string(current) + "/" + std::to_string(max)};
    setBarText(bar, text);
}

void GameState::drawBar(ProgressBar const& bar) const
{
    window->draw(bar.background);
    window->draw(bar.bar);
    window->draw(bar.text);
}
