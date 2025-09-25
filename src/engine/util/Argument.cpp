#include "bboc/engine/util/Argument.hpp"

namespace BBOC {
    Argument::Argument(std::string cmd, std::string longCmd, std::string description, int nbArgs, Callback callback, bool required)
        : _cmd(std::move(cmd)), _longCmd(std::move(longCmd)), _description(std::move(description)), _nbArgs(nbArgs),
        _required(required), _callback(std::move(callback)) {}

    void Argument::setArgs(std::vector<std::string> args)
    {
        _args = std::move(args);
    }

    void Argument::addArg(const std::string& arg)
    {
        _args.push_back(arg);
    }

    void Argument::execute()
    {
        _callback(_args);
        _executed = true;
    }

    std::string Argument::getCmd() const
    {
        return _cmd;
    }

    std::string Argument::getLongCmd() const
    {
        return _longCmd;
    }

    std::string Argument::getDescription() const
    {
        return _description;
    }

    int Argument::getNbArgs() const
    {
        return _nbArgs;
    }

    std::vector<std::string> Argument::getArgs() const
    {
        return _args;
    }

    bool Argument::isRequired() const
    {
        return _required;
    }

    bool Argument::isExecuted() const
    {
        return _executed;
    }
}
