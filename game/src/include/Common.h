#pragma once

#include "Excepetions.h"
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Vector2.hpp>
#include <iostream>
#include <stack>
#include <string>

using sf::Clock;
using sf::milliseconds;
using sf::Rect;
using sf::RenderWindow;
using sf::Vector2;
using std::cout;
using std::endl;
using std::string;

inline int const WIDTH{1920};
inline int const HEIGHT{1080};
inline string const TITLE{"Game"};
inline double const FPS{60.0};
