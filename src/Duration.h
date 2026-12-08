#pragma once
#include <iostream>
class Duration {
    long long minutes_ = 0;
public:
    explicit Duration(long long m = 0): minutes_(m) {}
    long long minutes() const { return minutes_; }
    Duration& operator+=(Duration b) { minutes_ += b.minutes_; return *this; }
    Duration& operator-=(Duration b) { minutes_ -= b.minutes_; return *this; }
    Duration& operator*=(int n) { minutes_ *= n; return *this; }
    Duration operator-() const { return Duration(-minutes_); }
};
inline Duration operator+(Duration a, Duration b) { return a += b; }
inline Duration operator-(Duration a, Duration b) { return a -= b; }
inline Duration operator*(Duration a, int n) { return a *= n; }
inline Duration operator*(int n, Duration a) { return a *= n; }
inline bool operator==(Duration a, Duration b) { return a.minutes()==b.minutes(); }
inline bool operator<(Duration a, Duration b) { return a.minutes()<b.minutes(); }
inline bool operator!=(Duration a, Duration b) { return !(a==b); }
inline bool operator>(Duration a, Duration b) { return b<a; }
inline bool operator<=(Duration a, Duration b) { return !(b<a); }
inline bool operator>=(Duration a, Duration b) { return !(a<b); }
std::ostream& operator<<(std::ostream&, Duration);
std::istream& operator>>(std::istream&, Duration&);
