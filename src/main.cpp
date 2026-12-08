#include "Schedule.h"
#include <iostream>
#include <chrono>
int main(){
    auto s=sample();
    auto print=[](const auto& v){for(const auto& x:v) std::cout<<x<<'\n';};
    std::cout<<"By code:\n"; print(s.sorted([](const Lesson&a,const Lesson&b){return a.code<b.code;}));
    std::cout<<"By teacher:\n"; print(s.sorted([](const Lesson&a,const Lesson&b){return a.teacher<b.teacher;},true));
    std::cout<<"By pair:\n"; print(s.sorted([](const Lesson&a,const Lesson&b){return a.pair<b.pair;},true));
    auto pred=[](const Lesson& l){return l.pair<=2;};
    std::cout<<"Early lessons:\n";print(s.filter(pred));
    std::cout<<"Count: "<<s.count(pred)<<"\nWorkload: "<<s.workload()<<" min\n";
    std::cout<<"Linear: "<<*s.find("OOP")<<"\nIndex: "<<*s.indexed("OOP")<<'\n';
    std::cout<<"Missing: "<<(!s.find("Unknown"))<<'\n';
    for(const auto& [teacher,lessons]:s.grouped()) std::cout<<teacher<<": "<<lessons.size()<<'\n';
    std::cout<<"Descriptions:\n";print(s.descriptions());
    std::cout<<"All valid: "<<s.all([](const Lesson& l){return l.pair>0;})<<" Any early: "<<s.any(pred)<<'\n';
    std::cout<<"Before removal: "<<s.size()<<'\n';s.remove([](const Lesson& l){return l.pair==4;});std::cout<<"After removal: "<<s.size()<<'\n';
}
