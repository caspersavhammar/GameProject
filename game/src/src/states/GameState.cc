#include "states/GameState.h"
#include "managers/CollisionManager.h"
#include "managers/UpdateManager.h"

GameState::GameState(RenderWindow* window, string const& level) :
    State(window, States::GamePlay), world{level}, player{new Player(&world)}, enemyManager{player, &gameView}
{
    CollisionManager cm{CollisionManager::getInstance()};
    UpdateManager um{UpdateManager::getInstance()};

    cm.addMovableCollider(player);
    um.addToUpdateVector(player);

    Player::resetXP();
    initUI();
    panToFollowPlayer(true);
}

GameState::~GameState()
{
    CollisionManager::getInstance().emptyColliders();
    UpdateManager::getInstance().cleanup();
}

States GameState::tick(float delta)
{
    if (paused)
    {
        paused = false;
        return States::Pause;
    }

    if (player->getIsDead())
        return States::GameOver;

    if (player->getXP() >= nextUpgrade && !NO_UPGRADES)
    {
        nextUpgrade += (nextUpgrade * 0.8);
        return States::Upgrade;
    }

    updateGame(delta);
    updateUI(delta);

    window->setView(gameView);

    return state;
}

void GameState::draw() const
{
    window->clear();

    drawWorld();
    drawEntities();
    /*window->draw(*player);*/

    if (SHOW_COLLIDERS == true)
    {
        drawCollidersDebug();
    }

    drawUI();
    window->display();
}

void GameState::handleInput(const InputEvent& event)
{
    Vector2f viewCenter = gameView.getCenter();
    Vector2f viewSize = gameView.getSize();

    Vector2f mousePos;
    mousePos.x = viewCenter.x - (viewSize.x / 2) + event.mousePos.x;
    mousePos.y = viewCenter.y - (viewSize.y / 2) + event.mousePos.y;

    switch (event.type)
    {
    case InputEvent::Move:
        player->setDirection(event.direction);
        break;

    case InputEvent::Attack:
        player->attack(true, mousePos);
        break;

    case InputEvent::Shoot:
        player->attack(false, mousePos);
        break;

    case InputEvent::Pause:
        break;
    case InputEvent::Escape:
        paused = true;
        break;

    case InputEvent::Dash:
        player->dash();
        break;
    case InputEvent::Up:
        break;
    case InputEvent::Down:
        break;
    case InputEvent::Right:
        break;
    case InputEvent::Left:
        break;
    case InputEvent::LClick:
        break;
    case InputEvent::RClick:
        break;
    case InputEvent::Enter:
        break;
    }
}

void GameState::handleResize()
{
    State::handleResize();

    gameView.setCenter(WIDTH / 2, HEIGHT / 2);
    guiView.setCenter(WIDTH / 2, HEIGHT / 2);
    gameView.setViewport(window->getView().getViewport());
    guiView.setViewport(window->getView().getViewport());
}

void GameState::initUI()
{
    textFont = AssetManager::getInstance().getFont("assets/pixel.ttf");

    unsigned int const height{48};

    initViews();
    handleResize();

    xpBar.init(Vector2f{PADDING, PADDING}, Vector2f{WIDTH - 2 * PADDING, height}, Color(56, 131, 207), textFont);
    hpBar.init(Vector2f{PADDING, HEIGHT - PADDING - height}, Vector2f{300, height}, Color(207, 71, 56), textFont);

    fpsCounter.setFont(textFont);
    fpsCounter.setCharacterSize(48);
    fpsCounter.setFillColor(Color::Yellow);
    fpsCounter.setPosition(PADDING, TILE * 3);
}

void GameState::initViews()
{
    gameView.setSize(WIDTH, HEIGHT);
    gameView.setCenter(player->getPosition());

    guiView.setSize(WIDTH, HEIGHT);
    guiView.setCenter(WIDTH / 2, HEIGHT / 2);
    guiView.setViewport(FloatRect(0, 0, 1, 1));
}

void GameState::updateGame(float delta)
{
    UpdateManager::getInstance().update(delta);
    CollisionManager::getInstance().update();

    /*player->tick(delta);*/
    enemyManager.tick(delta);

    panToFollowPlayer();
}

void GameState::updateUI(float delta)
{
    fpsUpdateTimer += delta;

    if (fpsUpdateTimer > 0.1f)
    {
        fpsCounter.setString("FPS: " + std::to_string(static_cast<int>(1.0f / delta)));
        fpsUpdateTimer = 0;
    }

    hpBar.update("HP", player->getHP(), player->getMaxHP());
    xpBar.update("XP", player->getXP(), nextUpgrade);
}

void GameState::drawWorld() const
{
    FloatRect viewBounds;
    Vector2f viewCenter{gameView.getCenter()};
    Vector2f viewSize{gameView.getSize()};

    viewBounds.left = viewCenter.x - (viewSize.x / 2.0f);
    viewBounds.top = viewCenter.y - (viewSize.y / 2.0f);
    viewBounds.width = viewSize.x;
    viewBounds.height = viewSize.y;

    for (auto const& tile : world.getWorld())
    {
        if (viewBounds.intersects(tile.second.getGlobalBounds()))
        {
            window->draw(tile.second);
        }
    }
}

void GameState::drawEntities() const
{
    UpdateManager::getInstance().draw(window);
    return;

    for (Entity* e : CollisionManager::getInstance().getAttacks())
    {
        window->draw(*e);
    }

    for (auto const& enemy : enemyManager.getActiveEnemies())
    {
        if (enemy->activeInTheField)
        {
            enemy->draw(window);
        }
    }
}

void GameState::drawUI() const
{
    window->setView(guiView);

    if (NO_UI)
    {
        return;
    }

    xpBar.draw(window);
    hpBar.draw(window);
    window->draw(fpsCounter);
}

void GameState::drawCollidersDebug() const
{
    sf::RectangleShape debugRectangle;
    debugRectangle.setFillColor(sf::Color::Transparent);
    debugRectangle.setOutlineColor(sf::Color::Red);
    debugRectangle.setOutlineThickness(2.0f);

    // Ritar spelarens bounding box
    sf::FloatRect bounds = player->getGlobalBounds();
    debugRectangle.setSize(sf::Vector2f(bounds.width, bounds.height));
    debugRectangle.setPosition(bounds.left, bounds.top);
    window->draw(debugRectangle);

    // Ritar attacker
    for (Entity* e : CollisionManager::getInstance().getAttacks())
    {
        bounds = e->getGlobalBounds();
        debugRectangle.setSize(sf::Vector2f(bounds.width, bounds.height));
        debugRectangle.setPosition(bounds.left, bounds.top);
        window->draw(debugRectangle);
    }

    // Ritar fiender
    for (auto const& enemy : enemyManager.getActiveEnemies())
    {
        if (enemy->activeInTheField)
        {
            bounds = enemy->getGlobalBounds();
            debugRectangle.setSize(sf::Vector2f(bounds.width, bounds.height));
            debugRectangle.setPosition(bounds.left, bounds.top);
            window->draw(debugRectangle);
        }
    }

    // Ritar kolliders inom vy
    sf::FloatRect viewBounds;
    sf::Vector2f viewCenter = gameView.getCenter();
    sf::Vector2f viewSize = gameView.getSize();
    viewBounds.left = viewCenter.x - (viewSize.x / 2.0f);
    viewBounds.top = viewCenter.y - (viewSize.y / 2.0f);
    viewBounds.width = viewSize.x;
    viewBounds.height = viewSize.y;

    for (Collider* c : CollisionManager::getInstance().getCollidersDebugRect(viewBounds))
    {
        bounds = c->getGlobalBounds();
        debugRectangle.setSize(sf::Vector2f(bounds.width, bounds.height));
        debugRectangle.setPosition(bounds.left, bounds.top);
        window->draw(debugRectangle);
    }
}

void GameState::panToFollowPlayer(bool instant)
{
    // View size
    float viewHeight{static_cast<float>(HEIGHT)};
    float viewWidth{viewHeight * RATIO};

    Vector2f worldSize{world.getWorldSize()};
    Vector2f playerPos{player->getPosition()};
    Vector2f centerPos{gameView.getCenter()};

    // Distance from edge to trigger pad
    float const DISTANCE{TILE * 10};
    // Smoother camera follow movement
    float SMOOTHING{0.05};

    if (instant)
        SMOOTHING = 1;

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
