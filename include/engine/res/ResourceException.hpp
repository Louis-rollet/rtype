#pragma once

#include <stdexcept>

namespace BBOC {
    class ResourceException : public std::runtime_error {
    public:
        ResourceException(const std::string &message) : std::runtime_error(message) {}
    };
};
