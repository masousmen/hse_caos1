#pragma once

#include <algorithm>
#include <cfenv>

struct Interval {
    Interval(double value = 0) : lower_(value), upper_(value) {
    }

    Interval(double lower, double upper) : lower_(lower), upper_(upper) {
    }

    Interval operator+(const Interval& other) const {
        Interval result;

        int old = std::fegetround();
        std::fesetround(FE_DOWNWARD);
        result.lower_ = Add(lower_, other.lower_);
        std::fesetround(FE_UPWARD);
        result.upper_ = Add(upper_, other.upper_);
        std::fesetround(old);
        return result;
    }

    Interval operator-() const {
        return {-upper_, -lower_};
    }

    Interval operator-(const Interval& other) const {
        Interval result;

        int old = std::fegetround();

        std::fesetround(FE_DOWNWARD);

        result.lower_ = Sub(lower_, other.upper_);

        std::fesetround(FE_UPWARD);

        result.upper_ = Sub(upper_, other.lower_);
        std::fesetround(old);

        return result;
    }

    Interval operator*(const Interval& other) const {
        Interval result;

        int old = std::fegetround();

        std::fesetround(FE_DOWNWARD);
        double tmp1 = Mul(lower_, other.lower_);
        double tmp2 = Mul(lower_, other.upper_);
        double tmp3 = Mul(upper_, other.lower_);
        double tmp4 = Mul(upper_, other.upper_);
        result.lower_ = std::min({tmp1, tmp2, tmp3, tmp4});
        std::fesetround(FE_UPWARD);
        tmp1 = Mul(lower_, other.lower_);
        tmp2 = Mul(lower_, other.upper_);
        tmp3 = Mul(upper_, other.lower_);
        tmp4 = Mul(upper_, other.upper_);
        result.upper_ = std::max({tmp1, tmp2, tmp3, tmp4});
        std::fesetround(old);

        return result;
    }

    Interval operator/(double denom) const {
        Interval result;
        int old = std::fegetround();
        std::fesetround(FE_DOWNWARD);
        result.lower_ = std::min(Div(lower_, denom), Div(upper_, denom));
        std::fesetround(FE_UPWARD);
        result.upper_ = std::max(Div(lower_, denom), Div(upper_, denom));
        std::fesetround(old);
        return result;
    }

    Interval& operator+=(const Interval& other) {
        return *this = *this + other;
    }

    Interval& operator-=(const Interval& other) {
        return *this = *this - other;
    }

    Interval& operator*=(const Interval& other) {
        return *this = *this * other;
    }

    Interval& operator/=(double denom) {
        return *this = *this / denom;
    }

    double GetLower() const {
        return lower_;
    }

    double GetUpper() const {
        return upper_;
    }

  private:
    double lower_;
    double upper_;

    double Add(double a, double b) const {
        volatile double res = a + b;
        return res;
    }

    double Sub(double a, double b) const {
        volatile double res = a - b;
        return res;
    }

    double Mul(double a, double b) const {
        volatile double res = a * b;
        return res;
    }

    double Div(double a, double b) const {
        volatile double res = a / b;
        return res;
    }
};
