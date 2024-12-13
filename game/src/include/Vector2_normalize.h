#pragma once
#include <SFML/Graphics.hpp>
#include <cmath>

using sf::Vector2f;

// Vector2f normalize(const Vector2f& vector)
// {
//     float length = std::sqrt(vector.x * vector.x + vector.y * vector.y);
//     if (length != 0)
//     {
//         return Vector2f(vector.x / length, vector.y / length);
//     }
//     return Vector2f(0.0f, 0.0f); // Return zero vector if the length is zero
// }