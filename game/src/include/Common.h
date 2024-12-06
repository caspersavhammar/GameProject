#pragma once

#include "Excepetions.h"
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <iostream>
#include <stack>
#include <string>
#include <vector>

using sf::Clock;
using sf::Color;
using sf::Font;
using sf::IntRect;
using sf::milliseconds;
using sf::Rect;
using sf::RenderWindow;
using sf::Sprite;
using sf::Text;
using sf::Texture;
using sf::Time;
using sf::Vector2;
using sf::Vector2f;
using sf::Vector2i;

using std::cout;
using std::endl;
using std::map;
using std::pair;
using std::string;
using std::vector;

// Viritual size of game board
inline int const WIDTH{1920};  // 60 32x32 tiles
inline int const HEIGHT{1088}; // 34 32x32 tiles
inline int const TILE{32};

// Aspect ratio for game view
inline float const RATIO{static_cast<float>(WIDTH) / HEIGHT};

inline string const TITLE{"TENTA TERRORS"};
inline double const FPS{60.0};
