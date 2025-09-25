#pragma once

#include <stdexcept>

namespace BBOC
{
    class MathRepresentationError : public std::runtime_error
    {
    public:
        explicit MathRepresentationError(const std::string &message) :
            std::runtime_error(message) {}
    };
};
