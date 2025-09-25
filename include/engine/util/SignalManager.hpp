#pragma once

#include "bboc/engine/util/Singleton.hpp"

#include <functional>
#include <csignal>

namespace BBOC
{
    class SignalManager
    {
        using SignalHandler = std::function<void(int)>;

    public:
        SignalManager() = default;

    private:
        static void handleSignals(int signal);

    public:
        void registerHandler(int signal, const SignalHandler& handler);

    private:
        std::unordered_map<int, std::vector<SignalHandler>> _signalHandlers;
    };

    extern Singleton<SignalManager> signalManager;
} // BBOC
