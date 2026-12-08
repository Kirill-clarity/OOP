#include "Lesson.h"
#include <typeinfo>
class Seminar final: public Lesson {
public:
 static inline int destroyed=0;
 using Lesson::Lesson;
 ~Seminar() override { ++destroyed; }
 std::string describe() const override { return name+" (seminar)"; }
 int duration() const override {return 60;}
 int capacity() const override {return 30;}
 Seminar* clone() const override {return new Seminar(*this);}
};
int main(int argc,char** argv){ if(argc!=2)return 1; int n=std::stoi(argv[1]); Schedule s; s.add(std::make_unique<Lecture>("A")); s.add(std::make_unique<LabLesson>("B",24)); s.add(std::make_unique<Lecture>("C")); Lecture a("A"); LabLesson b("B",24); bool ok=false; switch(n){case 0:{std::unique_ptr<Lesson> p=std::make_unique<LabLesson>(b);ok=p->capacity()==24;break;}case 1:ok=a.duration()!=b.duration();break;case 2:ok=s.totalDuration()==300;break;case 3:ok=s.filter([](const Lesson& p){return p.capacity()<30;}).size()==1;break;case 4:{std::unique_ptr<Lesson> p(b.clone());ok=typeid(*p)==typeid(b)&&p->describe()==b.describe();break;}case 5:{Seminar::destroyed=0;{Schedule t;t.add(std::make_unique<Seminar>("S"));t.add(std::make_unique<Seminar>("T"));}ok=Seminar::destroyed==2;break;}case 6:s.add(std::make_unique<Seminar>("S"));ok=s.totalDuration()==360&&s.longest()->duration()==120;break;}return ok?0:1;}
