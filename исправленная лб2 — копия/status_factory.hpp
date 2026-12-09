#ifndef STATUS_FACTORY_HPP
#define STATUS_FACTORY_HPP

#include "status.hpp"

class StatusFactory{
public:
    std::unique_ptr<Status> createRandom() const;
};

#endif