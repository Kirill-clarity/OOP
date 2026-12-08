#include "Lecture.h"
#include "LabLesson.h"
#include "Schedule.h"
void byValue(Lesson l) { std::cout << "Sliced: " << l.describe() << '\n'; }
int main() {
    Lecture l("Programming","101",1,3);
    byValue(l); std::cout << l.describe() << '\n' << '[' << l.describe(40) << "]\n";
    Schedule s;
    s.add(std::make_unique<Lecture>(l));
    s.add(std::make_unique<LabLesson>("OOP lab","202",1,15));
    s.add(std::make_unique<Seminar>("Math","303",2,"Algebra"));
    for(size_t i=0;i<s.size();++i) printCard(s.at(i));
    std::cout << "Day 1: " << s.byDay(1).size() << '\n';
}
