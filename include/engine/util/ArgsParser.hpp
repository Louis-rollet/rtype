#pragma once

#include "bboc/engine/util/Argument.hpp"

namespace BBOC
{
    class ArgsParser
    {
    public:
        ArgsParser() = default;
        ~ArgsParser() = default;

        bool parseArguments(int ac, char **av);

        void addArgument(const Argument &arg);
        void addArgument(const std::string &cmd, const std::string &longCmd, const std::string &description, int nbArgs,
                         const Argument::Callback &callback, bool required = false);
    protected:
        std::vector<Argument> _arguments;
    };
} // BBOC
