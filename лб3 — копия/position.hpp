#ifndef POSITION_HPP
#define POSITION_HPP

#include <algorithm>
#include <cstdlib>

class Position{
private:
    int x;
    int y;

public:
    Position(int x = 0, int y = 0) : x{x}, y{y} {}

    int getX() const{
        return this->x;
    }
    int getY() const{
        return this->y;
    }
    int distanceTo(const Position& other) const{
        return std::max(std::abs(this->x - other.x), std::abs(this->y - other.y));
    }
    bool operator == (const Position& other) const{
        return this->x == other.x && this->y == other.y;
    }
    bool operator != (const Position& other) const{
        return !(*this == other);
    }
};

#endif