#include "Schedule.h"
#include <cassert>
#include <memory>
#include <cstdlib>
template<class E,class F> void expect(F f) { bool caught=false; try { f(); } catch(const E&) { caught=true; } assert(caught); }
struct Probe { static int alive; Probe(){++alive;} Probe(const Probe&){throw std::runtime_error("copy");} ~Probe(){--alive;} }; int Probe::alive=0;
int main(int argc,char** argv) {
    if(argc!=2) return 1;
    Schedule s; s.add(Lesson("OOP","Ivanov","101",1));
    switch(std::atoi(argv[1])) {
    case 0: expect<LessonNotFound>([&]{s.get("X");}); break;
    case 1: expect<ScheduleError>([&]{s.get("X");}); break;
    case 2: try{s.get("XYZ"); assert(false);}catch(const LessonNotFound& e){assert(std::string(e.what()).find("XYZ")!=std::string::npos && e.context()=="XYZ");} break;
    case 3: expect<InvalidRecord>([]{Lesson("A","Ivanov","101",9);}); break;
    case 4: assert(!s.find("X")); break;
    case 5: {auto before=s.data(); expect<RoomBusy>([&]{s.importBatch({Lesson("A","Ivanov","102",2),Lesson("B","Ivanov","101",1)});}); assert(s.data()==before); break;}
    case 6: expect<RoomBusy>([&]{s.add(Lesson("A","Ivanov","101",1));}); s.add(Lesson("B","Ivanov","102",2)); assert(s.size()==2); break;
    case 7: {Probe p; expect<std::runtime_error>([&]{auto resource=std::make_unique<Probe>(); Probe q(p);}); assert(Probe::alive==1); break;}
    case 8: expect<TeacherNotFound>([&]{s.add(Lesson("A","Nobody","102",2));}); break;
    case 9: expect<InvalidRecord>([&]{s.add(Lesson("OOP","Ivanov","102",2));}); break;
    default: return 1;
    }
}
