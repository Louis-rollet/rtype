#pragma once

#include <exception>
#include <string>

namespace BBOC {
    class InvalidPacketException : public std::exception {
    public:
        explicit InvalidPacketException(const char *exception) : _exception(exception) {}

        [[nodiscard]] const char * what() const noexcept override {
            return _exception.c_str();
        }

    private:
        std::string _exception;
    };
}
