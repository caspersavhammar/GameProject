#pragma once

#include "Excepetions.h"
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Vector2.hpp>
#include <iostream>
#include <stack>
#include <string>

using sf::Clock;
using sf::Color;
using sf::Font;
using sf::milliseconds;
using sf::Rect;
using sf::RenderWindow;
using sf::Text;
using sf::Vector2;
using sf::Vector2f;

using std::cout;
using std::endl;
using std::string;

// Viritual size of game board
inline int const WIDTH{1920};
inline int const HEIGHT{1080};

// Aspect ratio for game view
inline float const RATIO{static_cast<float>(WIDTH) / HEIGHT};

inline string const TITLE{"TENTA TERRORS"};
inline double const FPS{60.0};
