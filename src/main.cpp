#include "Lesson.h"
#include <algorithm>
#include <fstream>
#include <set>
#include <sstream>
#include <numeric>
int main() {
    Duration a(80), b(40);
    std::cout << "a+b=" << a+b << " a-b=" << a-b << " a*3=" << a*3
              << " 3*a=" << 3*a << " -a=" << -a << '\n';
    Schedule s{{{"CS", "Petrenko", "201", 2, a}, {"Math", "Ivanenko", "101", 1, b},
        {"CS", "Petrenko", "201", 2, a}, {"English", "Bondar", "103", 3, a},
        {"Physics", "Koval", "102", 1, a}}};
    std::sort(s.lessons.begin(),s.lessons.end());
    for (const auto& l:s.lessons) std::cout << l << '\n';
    std::set<Lesson> unique(s.lessons.begin(),s.lessons.end());
    std::cout << "Vector: " << s.lessons.size() << ", set: " << unique.size() << '\n';
    std::cout << "Total minutes: " << std::accumulate(s.lessons.begin(),s.lessons.end(),Duration{},
        [](Duration d,const Lesson& l){return d+l.duration;}) << '\n';
    Lesson l=s.lessons.front(); std::istringstream bad("CS Teacher Room bad 80");
    if (!(bad >> l)) std::cout << "Invalid format rejected\n";
    { std::ofstream out("catalog.txt"); s.save(out); if (!out) return 1; }
    std::cout << "Saved catalog.txt\n";
    Schedule restored; std::ifstream in("catalog.txt");
    if (!restored.load(in)) return 1;
    std::cout << "Loaded catalog.txt\n";
    bool equal = s.lessons==restored.lessons;
    for (std::size_t i=0; equal && i<s.lessons.size(); ++i)
        equal = s.lessons[i].teacher==restored.lessons[i].teacher && s.lessons[i].duration==restored.lessons[i].duration;
    std::cout << "Catalog restored without loss: " << std::boolalpha << equal << '\n';
    return equal?0:1;
}
