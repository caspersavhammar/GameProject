#pragma once

#include <stdexcept>
#include <string>

/** @file Exceptions.h
 *  @brief Custom exceptions used by the game.
 */

/** @brief Failed to open file exception */
class OpenFileException : public std::runtime_error
{
public:
    /** @brief Default constructor. */
    OpenFileException() : std::runtime_error("Couldn't open file!") {};

    /** @brief Constructor with a filename.
     *  @param file The file that could not be opened.
     */
    OpenFileException(std::string const& file) : std::runtime_error("Couldn't open " + file + "!") {};
};
