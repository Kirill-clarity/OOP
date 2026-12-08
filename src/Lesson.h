#pragma once
#include "Duration.h"
#include <string>
#include <tuple>
#include <vector>
struct Lesson {
    std::string code, teacher, room;
    int period = 1;
    Duration duration;
};
// Composite key: discipline, room and period.
inline auto key(const Lesson& a) { return std::tie(a.code,a.room,a.period); }
inline bool operator==(const Lesson& a,const Lesson& b) { return key(a)==key(b); }
inline bool operator!=(const Lesson& a,const Lesson& b) { return !(a==b); }
inline bool operator<(const Lesson& a,const Lesson& b) { return key(a)<key(b); }
std::ostream& operator<<(std::ostream&,const Lesson&);
std::istream& operator>>(std::istream&,Lesson&);
struct Schedule {
    std::vector<Lesson> lessons;
    void save(std::ostream& out) const;
    bool load(std::istream& in);
};
