#pragma once

#include <string>
#include <vector>
#include <functional>
#include <optional>

namespace BBOC
{
    class Argument
    {
    public:
        using Callback = std::function<void(const std::vector<std::string> &)>;

        Argument(std::string cmd, std::string longCmd, std::string description, int nbArgs, Callback callback, bool required = false);
        ~Argument() = default;

        void setArgs(std::vector<std::string> args);
        void addArg(const std::string& arg);
        void execute();

        [[nodiscard]] std::string getCmd() const;
        [[nodiscard]] std::string getLongCmd() const;
        [[nodiscard]] std::string getDescription() const;
        [[nodiscard]] int getNbArgs() const;
        [[nodiscard]] std::vector<std::string> getArgs() const;

        [[nodiscard]] bool isRequired() const;
        [[nodiscard]] bool isExecuted() const;

    protected:
        std::string _cmd;
        std::string _longCmd;
        std::string _description;
        int _nbArgs;
        std::vector<std::string> _args;
        bool _required = false;

        Callback _callback;

    private:
        bool _executed = false;
    };
} // BBOC
