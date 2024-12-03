#pragma once

#include <stdexcept>

class OpenFileException : public std::runtime_error
{
public:
    OpenFileException() : std::runtime_error("File could not be opened") {};
};
