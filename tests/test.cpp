#include "SlotList.h"
#include "SlotListV2.h"
#include <iostream>
void check(bool ok) { if(!ok) throw std::runtime_error("test failed"); }
template<class T> void test() {
    T a; a.add("Monday"); T b(a); check(b.at(0)=="Monday");
    a.at(0)="Tuesday"; check(b.at(0)=="Monday");
    T c; c.add("old"); c=b; check(c.at(0)=="Monday");
    c=c; check(c.size()==1 && c.at(0)=="Monday");
    T d(std::move(c)); check(d.at(0)=="Monday");
    if constexpr(std::is_same_v<T,SlotList>) check(c.size()==0);
    c=std::move(d); check(c.at(0)=="Monday");
    if constexpr(std::is_same_v<T,SlotList>) check(d.size()==0);
    bool caught=false; try { c.at(99); } catch(const std::out_of_range&) { caught=true; } check(caught);
}
int main(){ test<SlotList>(); test<SlotListV2>(); std::cout<<"All tests passed\n"; }
