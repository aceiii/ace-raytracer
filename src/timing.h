#pragma once

#include <chrono>


class Timer {
public:
    typedef std::chrono::duration<double, std::nano> nanoseconds;
    typedef std::chrono::duration<double, std::micro> microseconds;
    typedef std::chrono::duration<double, std::milli> milliseconds;
    typedef std::chrono::duration<double> seconds;

    Timer() = default;

    void Zero() {
        start_ = std::chrono::high_resolution_clock::now();
    }

    template<typename T = seconds>
    double Duration() const {
        using namespace std::chrono;
        const auto end = high_resolution_clock::now();
        const auto diff = duration_cast<T>(end - start_);
        return diff.count();
    }

private:
    std::chrono::time_point<std::chrono::high_resolution_clock> start_ = std::chrono::high_resolution_clock::now();
};
