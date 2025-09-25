#include "bboc/engine/util/SignalManager.hpp"

namespace BBOC
{
    void SignalManager::registerHandler(int signal, const SignalHandler& handler)
    {
        if (_signalHandlers.find(signal) == _signalHandlers.end()) {
            _signalHandlers[signal] = std::vector<SignalHandler>();
            std::signal(signal, &SignalManager::handleSignals);
        }

        _signalHandlers[signal].push_back(handler);
    }

    void SignalManager::handleSignals(int signal)
    {
        auto &handlers = signalManager->_signalHandlers;

        if (handlers.find(signal) == handlers.end()) {
            std::exit(signal);
            return;
        }

        for (auto &handler : handlers[signal])
            handler(signal);
    }

    Singleton<SignalManager> signalManager;
} // BBOC