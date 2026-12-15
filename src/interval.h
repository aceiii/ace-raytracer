#ifndef __INTERVAL_H__
#define __INTERVAL_H__

#include "constants.hpp"

class interval {
public:
    double min, max;

    inline interval(): min(+constants::kInfinity), max(-constants::kInfinity) {} // Default interval is empty

    inline interval(double _min, double _max): min(_min), max(_max) {}

    inline interval(const interval& a, const interval& b)
        : min(fmin(a.min, b.min)), max(fmax(a.max, b.max)) {}

    inline bool contains(double x) const {
        return min <= x && x <= max;
    }

    inline bool surrounds(double x) const {
        return min < x && x < max;
    }

    inline double clamp(double x) const {
        if (x < min) {
            return min;
        }
        if (x > max) {
            return max;
        }
        return x;
    }

    inline double size() const {
        return max - min;
    }

    inline interval expand(double delta) const {
        auto padding = delta / 2;
        return interval(min - padding, max + padding);
    }

    static const interval empty, universe;
};

inline const interval interval::empty = interval(+constants::kInfinity, -constants::kInfinity);
inline const interval interval::universe = interval(-constants::kInfinity, +constants::kInfinity);

inline interval operator+(const interval& ival, double displacement) {
    return interval(ival.min + displacement, ival.max + displacement);
}

inline interval operator+(double displacement, const interval& ival) {
    return ival + displacement;
}

#endif//__INTERVAL_H__
