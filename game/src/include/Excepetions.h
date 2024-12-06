#pragma once

#include <stdexcept>
#include <string>

class OpenFileException : public std::runtime_error
{
public:
    OpenFileException() : std::runtime_error("Couldn't open file!") {};
    OpenFileException(std::string const& file) : std::runtime_error("Couldn't open " + file + "!") {};
};
