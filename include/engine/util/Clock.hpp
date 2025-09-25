#pragma once

#include <chrono>

namespace BBOC {
    class Clock {
    private:
        static constexpr int DEFAULT_FREQUENCY = 60;

        using TimePoint = std::chrono::time_point<std::chrono::steady_clock>;

    public:
        Clock(int frequency = -1);

        void setFrequency(int frequency);
        int getFrequency() const;
        double getTargetCycleTime() const;
        double getDelta() const;

        void start();
        void stop();
        bool wait();
        void reset();

    protected:
        double _frequency;

        TimePoint _start;
        TimePoint _end;
    };
};
