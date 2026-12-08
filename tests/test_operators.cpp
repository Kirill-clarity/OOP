#include "Lesson.h"
#include <algorithm>
#include <sstream>
#include <set>
int main(int argc,char** argv) {
    Duration a(80),b(40),c=a; c+=b;
    Lesson x{"A","Teacher A","101",1,a}, y{"B","Teacher B","102",2,b};
    std::vector<Lesson> v{y,x}; std::sort(v.begin(),v.end());
    std::ostringstream out; out<<a;
    std::istringstream good("120"),bad("12x"); Duration d;
    good>>d; bool read=bool(good)&&d==Duration(120); bad>>d;
    std::ostringstream row; row<<x; std::istringstream input(row.str()); Lesson z; input>>z;
    bool checks[]={a+b==b+a,a+b==c,a==a && ((a==b)==(b==a)),a>b && !(a<b),v.front()==x,out.str()=="80",read,bad.fail()&&d==Duration(120),bool(input)&&z==x&&z.teacher==x.teacher&&z.duration==x.duration,3*a==a*3};
    int i=argc>1?std::stoi(argv[1]):0; return checks[i]?0:1;
}
