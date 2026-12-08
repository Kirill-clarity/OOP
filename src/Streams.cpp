#include "Lesson.h"
#include <iomanip>
#include <sstream>
std::ostream& operator<<(std::ostream& out, Duration d) { return out << d.minutes(); }
std::istream& operator>>(std::istream& in, Duration& d) {
    std::string token; long long m; char extra;
    if (in >> token) {
        std::istringstream s(token);
        if ((s >> m) && !(s >> extra)) d = Duration(m);
        else in.setstate(std::ios::failbit);
    }
    return in;
}
std::ostream& operator<<(std::ostream& out,const Lesson& a) {
    return out << std::quoted(a.code) << ' ' << std::quoted(a.teacher)
        << ' ' << std::quoted(a.room) << ' ' << a.period << ' ' << a.duration;
}
std::istream& operator>>(std::istream& in,Lesson& a) {
    Lesson temp;
    if ((in >> std::quoted(temp.code) >> std::quoted(temp.teacher)
        >> std::quoted(temp.room) >> temp.period >> temp.duration)
        && !temp.code.empty() && !temp.teacher.empty() && !temp.room.empty()
        && temp.period > 0 && temp.duration.minutes() > 0) a = temp;
    else in.setstate(std::ios::failbit);
    return in;
}
void Schedule::save(std::ostream& out) const {
    for (const auto& a: lessons) out << a << '\n';
}
bool Schedule::load(std::istream& in) {
    std::vector<Lesson> temp; std::string line;
    while (std::getline(in,line)) {
        std::istringstream row(line); Lesson a;
        if (!(row >> a)) return false;
        row >> std::ws; if (!row.eof()) return false;
        temp.push_back(a);
    }
    if (!in.eof() || in.bad()) return false;
    lessons.swap(temp); return true;
}
