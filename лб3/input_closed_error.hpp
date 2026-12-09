#ifndef INPUT_CLOSED_ERROR_HPP
#define INPUT_CLOSED_ERROR_HPP

#include <stdexcept>

class InputClosedError : public std::runtime_error{
public:
    InputClosedError() : std::runtime_error{"Input closed"} {}
};

#endif