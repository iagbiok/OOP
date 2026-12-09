#ifndef STATUS_FACTORY_HPP
#define STATUS_FACTORY_HPP

#include <memory>
#include <string>

#include "status.hpp"

class StatusFactory{
public:
    std::unique_ptr<Status> createRandom() const;
    std::unique_ptr<Status> create(const std::string& name, int strength) const;
};

#endif