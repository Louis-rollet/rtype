#include "bboc/engine/subsystem/SubsystemRunner.hpp"

#include "bboc/engine/subsystem/SubsystemManager.hpp"

#include <spdlog/spdlog.h>

#include <utility>

namespace BBOC {
    SubsystemRunner::SubsystemRunner(SubsystemManager &subsystemManager, Constructor constructor) :
        _subsystemManager(subsystemManager),
        _constructor(std::move(constructor)) {}

    SubsystemRunner::~SubsystemRunner() {
        this->stop();
    }

    void SubsystemRunner::loop() {
        this->_subsystem = this->_constructor();
        this->_semaphore.release();

        SPDLOG_TRACE("Subsystem constructed in thread #{}",
                     std::hash<std::thread::id>{}(std::this_thread::get_id()));

        while (this->_running) {
            this->_subsystem->tick();
            this->_subsystemManager.notify();
        }

        SPDLOG_TRACE("Subsystem thread #{} has exited from its loop",
                     std::hash<std::thread::id>{}(std::this_thread::get_id()));

        this->_subsystem.reset();

        SPDLOG_TRACE("Subsystem destroyed in thread #{}",
                     std::hash<std::thread::id>{}(std::this_thread::get_id()));
    }

    void SubsystemRunner::start() {
        if (this->_running)
            return;

        this->_running = true;
        this->_thread = std::thread(&SubsystemRunner::loop, this);

        SPDLOG_TRACE("Subsystem thread #{} started",
                     std::hash<std::thread::id>{}(this->_thread.get_id()));

        this->_semaphore.acquire();

        SPDLOG_TRACE("Subsystem thread #{} is ready",
                     std::hash<std::thread::id>{}(this->_thread.get_id()));
    }

    void SubsystemRunner::stop() {
        if (!this->_running)
            return;

        #if defined(BBOC_VERBOSE_LOGS)
        std::hash<std::thread::id> threadHasher;
        std::size_t threadId = threadHasher(this->_thread.get_id());
        #endif

        SPDLOG_TRACE("Subsystem thread #{} is stopping", threadId);

        this->_running = false;
        this->_subsystem->trip();
        this->_subsystem->cycle();
        this->_thread.join();

        SPDLOG_TRACE("Subsystem thread #{} stopped", threadId);
    }

    void SubsystemRunner::cycle() {
        this->_subsystem->cycle();
    }
}
