#include "states/GameState.h"
#include "managers/CollisionManager.h"

GameState::GameState(RenderWindow* window, string const& level) :
    State(window, States::GamePlay), level{level}, player{&world}, enemyManager{&player}
{
    world = levelManager.loadLvl(level);
    CollisionManager::getInstance().addCollider(&player);
    initUI();
}

States GameState::tick(float delta)
{
    if (paused)
    {
        paused = false;
        return States::Pause;
    }

    CollisionManager::getInstance().update(delta);

    player.tick(delta);
    enemyManager.tick(delta);

    panToFollowPlayer();

    fpsUpdateTimer += delta;
    if (fpsUpdateTimer > 0.1f)
    {
        fpsCounter.setString("FPS: " + std::to_string(static_cast<int>(1.0f / delta)));
        fpsUpdateTimer = 0;
    }

    window->setView(gameView);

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
    for (auto const& enemy : enemyManager.cachedEnemies)
    {
        if (enemy->activeInTheField)
        {
            window->draw(*enemy);
        }
    }

    window->draw(player);

    window->setView(guiView);

    drawBar(xpBar);
    drawBar(hpBar);

    window->draw(ammoText);
    window->draw(weaponText);
    // window->draw(reloadIndicator);
    window->draw(fpsCounter);

    window->display();
}

void GameState::handleInput(const InputEvent& event)
{
    Vector2f viewCenter = gameView.getCenter();
    Vector2f viewSize = gameView.getSize();

    Vector2f mousePos;
    mousePos.x = viewCenter.x - (viewSize.x / 2) + event.mousePos.x;
    mousePos.y = viewCenter.y - (viewSize.y / 2) + event.mousePos.y;

    if (event.type == InputEvent::Move)
    {
        player.setDirection(event.direction);
    }

    if (event.type == InputEvent::Attack)
    {
        player.attack(true, mousePos);
    }
    if (event.type == InputEvent::Shoot)
    {
        player.attack(false, mousePos);
        // cout << "Game v: " << gameView.getCenter().x << ", " << gameView.getCenter().y << endl;
        // cout << "Player: " << player.getPosition().x << ", " << player.getPosition().y << endl;
        // cout << "Mouse:  " << mousePos.x << "," << mousePos.y << endl;
    }
    if (event.type == InputEvent::Pause || event.type == InputEvent::Escape)
    {
        paused = true;
    }

    if (event.type == InputEvent::Dash)
    {
        player.dash();
    }
}

void GameState::initUI()
{
    if (!textFont.loadFromFile("assets/pixel.ttf"))
        throw OpenFileException("assets/pixel.ttf");

    unsigned int const height{48};

    gameView.setSize(WIDTH, HEIGHT);
    gameView.setCenter(player.getPosition());

    guiView.setSize(WIDTH, HEIGHT);
    guiView.setCenter(WIDTH / 2, HEIGHT / 2);
    guiView.setViewport(FloatRect(0, 0, 1, 1));

    handleResize();

    initBar(xpBar, Vector2f{PADDING, PADDING}, Vector2f{WIDTH - 2 * PADDING, height}, Color(56, 131, 207));
    updateBar(xpBar, "XP", 100, 1000);

    initBar(hpBar, Vector2f{PADDING, HEIGHT - PADDING - height}, Vector2f{300, height}, Color(207, 71, 56));
    updateBar(hpBar, "HP", 50, 100);

    fpsCounter.setFont(textFont);
    fpsCounter.setCharacterSize(48);
    fpsCounter.setFillColor(Color::Yellow);
    fpsCounter.setPosition(PADDING, TILE * 3);

    window->setVerticalSyncEnabled(true);
}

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

    FloatRect bounds = bar.text.getLocalBounds();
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

void GameState::panToFollowPlayer()
{
    // View size
    float viewHeight{static_cast<float>(HEIGHT)};
    float viewWidth{viewHeight * RATIO};

    Vector2f worldSize{world.getWorldSize()};
    Vector2f playerPos{player.getPosition()};
    Vector2f centerPos{gameView.getCenter()};

    // Distance from edge to trigger pad
    float const DISTANCE{TILE * 10};
    // Smoother camera follow movement
    float const SMOOTHING{0.05};

    // Calculate distances from edge
    float left = centerPos.x - (viewWidth / 2) + DISTANCE;
    float right = centerPos.x + (viewWidth / 2) - DISTANCE;
    float top = centerPos.y - (viewHeight / 2) + DISTANCE;
    float bottom = centerPos.y + (viewHeight / 2) - DISTANCE;

    // If close to the edge, pan camera with smoothing
    if (playerPos.x < left)
        centerPos.x += (playerPos.x - left) * SMOOTHING;
    if (playerPos.x > right)
        centerPos.x += (playerPos.x - right) * SMOOTHING;
    if (playerPos.y < top)
        centerPos.y += (playerPos.y - top) * SMOOTHING;
    if (playerPos.y > bottom)
        centerPos.y += (playerPos.y - bottom) * SMOOTHING;

    // Clamp camera position at the end of the world
    centerPos.x = std::clamp(centerPos.x, viewWidth / 2, worldSize.x - viewWidth / 2);
    centerPos.y = std::clamp(centerPos.y, viewHeight / 2, worldSize.y - viewHeight / 2);

    // Set view size, might not be needed
    gameView.setSize(viewWidth, viewHeight);
    // Set the new center
    gameView.setCenter(centerPos);
}

void GameState::handleResize()
{
    State::handleResize();

    gameView.setCenter(WIDTH / 2, HEIGHT / 2);
    guiView.setCenter(WIDTH / 2, HEIGHT / 2);
    gameView.setViewport(window->getView().getViewport());
    guiView.setViewport(window->getView().getViewport());
}
