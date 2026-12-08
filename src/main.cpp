#include "Schedule.h"
#include <iostream>
#include <array>
struct Row { const char* code; const char* teacher; const char* room; int pair; };
std::vector<std::string> load(Schedule& s, const std::vector<Row>& rows) {
    std::vector<std::string> errors;
    for(const auto& r:rows) {
        try { s.add(Lesson(r.code,r.teacher,r.room,r.pair)); }
        catch(const ScheduleError& e) { errors.push_back(e.what()); }
    }
    return errors;
}
int main() {
    try {
        Schedule s;
        std::vector<Row> rows={{"OOP","Ivanov","101",1},{"Math","Petrenko","101",1},{"DB","Ivanov","102",2},{"Bad","Ivanov","103",9},{"Web","Petrenko","103",3},{"Unknown","Nobody","104",4},{"Physics","Ivanov","104",4},{"English","Shevchenko","105",5},{"History","Petrenko","106",6},{"Networks","Ivanov","107",7}};
        auto errors=load(s,rows);
        for(const auto& e:errors) std::cout<<e<<'\n';
        std::cout<<"Loaded "<<s.size()<<" of "<<rows.size()<<'\n';
        std::cout<<"Before batch: "<<s.size()<<'\n';
        s.importBatch({Lesson("New","Ivanov","108",8),Lesson("Conflict","Ivanov","101",1)});
    } catch(const RoomBusy& e) { std::cout<<"Batch rejected: "<<e.what()<<'\n'; }
    catch(const InvalidRecord& e) { std::cerr<<e.what()<<'\n'; return 1; }
    catch(const TeacherNotFound& e) { std::cerr<<e.what()<<'\n'; return 1; }
    catch(const LessonNotFound& e) { std::cerr<<e.what()<<'\n'; return 1; }
    catch(const ScheduleError& e) { std::cerr<<e.what()<<'\n'; return 1; }
    catch(const std::exception& e) { std::cerr<<e.what()<<'\n'; return 1; }
    catch(...) { return 1; }
}
