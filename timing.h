#pragma once
#include <chrono>

namespace timing {

using Clock = std::chrono::steady_clock;

inline volatile long long g_sink = 0;
inline void sink(long long value) { g_sink = value; }

template <class F>
double averageUs(F&& f, int reps) {
    const auto t1 = Clock::now();
    for (int i = 0; i < reps; ++i) f();
    const auto t2 = Clock::now();
    return std::chrono::duration<double, std::micro>(t2 - t1).count() / reps;
}

template <class P, class F>
double averagePreparedUs(P&& prepare, F&& run, int reps) {
    double totalUs = 0;
    for (int i = 0; i < reps; ++i) {
        prepare();
        const auto t1 = Clock::now();
        run();
        const auto t2 = Clock::now();
        totalUs += std::chrono::duration<double, std::micro>(t2 - t1).count();
    }
    return totalUs / reps;
}

}
