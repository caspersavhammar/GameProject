#pragma once

#include "Common.h"
#include "entities/Collider.h"
#include <SFML/Graphics/RenderWindow.hpp>

class UpdateManager
{
public:
    static UpdateManager& getInstance();

    // TODO: rename
    void addToUpdateVector(Collider*);
    void update(float delta);
    void cleanup();
    void draw(sf::RenderWindow*);

private:
    UpdateManager() = default;
    static UpdateManager* instance;

    vector<Collider*> updateable{};
    vector<Collider*> graveyard{};
};
