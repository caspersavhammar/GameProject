#pragma once

#include "Excepetions.h"
#include <SFML/Graphics.hpp>
#include <cmath>
#include <iostream>
#include <stack>
#include <string>
#include <vector>

/** @file Common.h
 *  @brief Common includes, using declarations, and global constants used throughout the game.
 */

using sf::CircleShape;
using sf::Clock;
using sf::Color;
using sf::FloatRect;
using sf::Font;
using sf::IntRect;
using sf::Rect;
using sf::RectangleShape;
using sf::RenderWindow;
using sf::Sprite;
using sf::Text;
using sf::Texture;
using sf::Time;
using sf::Vector2f;
using sf::Vector2i;
using sf::View;

using std::cout;
using std::endl;
using std::map;
using std::pair;
using std::string;
using std::vector;

// Viritual size of game board
inline unsigned int const WIDTH{1920};  // 60 32x32 tiles
inline unsigned int const HEIGHT{1088}; // 34 32x32 tiles
inline unsigned int const TILE{32};
inline unsigned int const PADDING{32};

// Aspect ratio for game view
inline float const RATIO{static_cast<float>(WIDTH) / HEIGHT};

inline string const TITLE{"Game"};
inline double const FPS{60.0};

// Debug-flags, based on terminal arguments
inline bool NO_ENEMIES{false};
inline bool NO_UPGRADES{false};
inline bool NO_UI{false};
inline bool NO_DAMAGE{false};
inline bool SHOW_COLLIDERS{false};
inline bool DEBUG{false};
