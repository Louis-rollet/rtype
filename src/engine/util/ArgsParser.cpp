#include "bboc/engine/util/ArgsParser.hpp"

#include <iostream>
#include <sstream>
#include <format>

namespace BBOC
{
    void ArgsParser::addArgument(const BBOC::Argument &arg)
    {
        _arguments.push_back(arg);
    }

    void ArgsParser::addArgument(const std::string &cmd, const std::string &longCmd, const std::string &description, int nbArgs,
                                 const BBOC::Argument::Callback &callback, bool required)
    {
        _arguments.emplace_back(cmd, longCmd, description, nbArgs, callback, required);
    }

    bool ArgsParser::parseArguments(int ac, char **av)
    {
        Argument help = Argument("-h", "--help", "This help message.", 1, [this](const std::vector<std::string> &) {
            std::cout << "USAGE:" << std::endl;
#if defined(BBOC_CLIENT)
            std::cout << "\t./rtype_client [OPTIONS]" << std::endl;
#elif defined(BBOC_SERVER)
            std::cout << "\t./rtype_server [OPTIONS]" << std::endl;
#endif
            std::cout << "OPTIONS:" << std::endl;
            
            for (auto &arg : _arguments) {
                std::stringstream ss(arg.getCmd());

                ss << std::format("{:<2}", arg.getCmd());
                if (!arg.getLongCmd().empty())
                    ss << ", " << std::format("{:<20}", arg.getLongCmd());
                
                std::cout << "\t" << ss.str() << arg.getDescription() << std::endl;
            }

            std::cout << "DESCRIPTION:" << std::endl;
            std::cout << "\tBBOC R-Type is a replication of the real R-Type but with multiplayer system." << std::endl;
        });

        _arguments.push_back(help);

        if (ac == 2 && (std::string(av[1]) == "-h" || std::string(av[1]) == "--help")) {
            help.execute();
            return false;
        }

        for (int i = 1; i < ac; i++) {
            bool found = false;

            for (auto &arg : _arguments) {
                if (arg.getCmd() != av[i] && arg.getLongCmd() != av[i])
                    continue;

                std::vector<std::string> args;
                
                if (ac < i + arg.getNbArgs() + 1) {
                    std::cerr << "Invalid number of arguments for " << arg.getCmd() << std::endl;
                    return false;
                }

                for (int j = 0; j < arg.getNbArgs(); j++)
                    args.emplace_back(av[i + j + 1]);

                i += arg.getNbArgs();
                arg.setArgs(args);
                arg.execute();
                found = true;
            }

            if (!found) {
                std::cerr << "Invalid argument: " << av[i] << std::endl;
                return false;
            }
        }

        for (auto &arg : _arguments) {
            if (arg.isRequired() && !arg.isExecuted()) {
                std::cerr << "Missing required argument: " << arg.getCmd() << std::endl;
                return false;
            }
        }

        return true;
    }
}
