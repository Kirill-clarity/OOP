#include "Lecture.h"
#include "LabLesson.h"
#include "Schedule.h"
#include <cassert>
struct Probe : Lesson { int& n; Probe(int& x):Lesson("probe","1",1),n(x){++n;} ~Probe(){--n;} };
int main(int argc,char** argv) {
    if(argc!=2) return 1;
    int test=std::stoi(argv[1]); Lecture l("OOP","101",1,3); LabLesson lab("Lab","202",1,15);
    Schedule s; s.add(std::make_unique<Lecture>(l)); s.add(std::make_unique<LabLesson>(lab));
    switch(test){
    case 0: printCard(l); printCard(lab); break;
    case 1: assert(l.title()=="OOP" && l.room()=="101" && l.day()==1); break;
    case 2: assert(dynamic_cast<const Lecture*>(&s.at(0)) && dynamic_cast<const LabLesson*>(&s.at(1))); break;
    case 3: { int n=0; {Schedule temp; temp.add(std::make_unique<Probe>(n)); assert(n==1);} assert(n==0); break; }
    case 4: assert(l.describe()=="OOP (lecture)" && l.describe(40).size()==40); break;
    case 5: assert(s.byDay(1).size()==2 && s.byDay(2).empty()); break;
    default: return 1;
    }
}
