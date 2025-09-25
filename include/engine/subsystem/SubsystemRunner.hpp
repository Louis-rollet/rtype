#pragma once

#include "bboc/engine/subsystem/Subsystem.hpp"

#include <functional>
#include <thread>
#include <semaphore>

namespace BBOC {
    class SubsystemManager;

    class SubsystemRunner {
    private:
        using Constructor = std::function<std::shared_ptr<Subsystem>()>;

    public:
        SubsystemRunner(SubsystemManager &subsystemManager, Constructor constructor);
        ~SubsystemRunner();

    private:
        void loop();

    public:
        void start();
        void stop();
        void cycle();

        std::shared_ptr<Subsystem> get() { return this->_subsystem; }

    private:
        SubsystemManager &_subsystemManager;

        std::function<std::shared_ptr<Subsystem>()> _constructor;
        std::shared_ptr<Subsystem> _subsystem{nullptr};
        std::binary_semaphore _semaphore{0};

        bool _running{false};
        std::thread _thread;
    };
}
