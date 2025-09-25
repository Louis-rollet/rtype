#pragma once

#include <string>

#include <cstddef>

namespace BBOC {
    class IResource {
    public:
        virtual const std::string & path() const = 0;
        virtual const void * data() const = 0;
        virtual std::size_t size() const = 0;
    };
};
