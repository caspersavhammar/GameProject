#pragma once

#include "Excepetions.h"
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Vector2.hpp>
#include <stack>
#include <string>

using sf::Rect;
using sf::RenderWindow, sf::Clock, sf::milliseconds;
using sf::Vector2;
using std::string;

extern int const WIDTH{1920};
extern int const HEIGHT{1080};
extern string const TITLE{"Game"};
extern double const FPS{60.0};
