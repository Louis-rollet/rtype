#include "bboc/engine/util/Clock.hpp"

#include <thread>

namespace BBOC {
    using Milliseconds = std::chrono::duration<double, std::milli>;

    Clock::Clock(int frequency) {
        if (frequency < 0)
            frequency = Clock::DEFAULT_FREQUENCY;

        this->reset();
        this->setFrequency(frequency);
    }

    void Clock::setFrequency(int frequency) {
        this->_frequency = frequency;
    }

    int Clock::getFrequency() const {
        return static_cast<int>(this->_frequency);
    }

    double Clock::getTargetCycleTime() const {
        return 1000.0 / this->_frequency;
    }

    double Clock::getDelta() const {
        if (this->_start == TimePoint::min() || this->_end == TimePoint::min())
            throw std::runtime_error("Clock has not been started or stopped");

        double delta = std::chrono::duration_cast<Milliseconds>(this->_end - this->_start).count();
        return delta;
    }

    void Clock::start() {
        if (this->_start != TimePoint::min())
            throw std::runtime_error("Clock has already been started");

        this->_start = std::chrono::steady_clock::now();
    }

    void Clock::stop() {
        if (this->_end != TimePoint::min())
            throw std::runtime_error("Clock has already been stopped");

        this->_end = std::chrono::steady_clock::now();
    }

    bool Clock::wait() {
        double sleepTime = this->getTargetCycleTime() - this->getDelta();

        if (sleepTime > 0)
            std::this_thread::sleep_for(Milliseconds(sleepTime));

        return sleepTime <= 0;
    }

    void Clock::reset() {
        this->_start = TimePoint::min();
        this->_end   = TimePoint::min();
    }
}
