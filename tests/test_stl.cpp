#include "Schedule.h"
#include <iostream>
int main(int argc,char** argv){
 if(argc!=2)return 1;
 auto s=sample(); Schedule e; bool ok=false;
 auto early=[](const Lesson& l){return l.pair<=2;};
 switch(std::stoi(argv[1])){
 case 0:ok=s.find("OOP")->room=="101";break;
 case 1:ok=!s.find("missing")&&!s.indexed("missing");break;
 case 2:ok=s.filter(early).size()==4;break;
 case 3:ok=e.filter(early).empty();break;
 case 4:ok=s.count(early)==4;break;
 case 5:ok=s.workload()==720&&e.workload()==0;break;
 case 6:{auto v=s.sorted([](const Lesson&a,const Lesson&b){return a.pair<b.pair;},true);ok=v[0].code=="Math"&&v[1].code=="Web"&&v[2].code=="OOP";break;}
 case 7:ok=s.grouped().at("Ivanov").size()==3;break;
 case 8:ok=s.indexed("Physics")->code==s.find("Physics")->code;break;
 case 9:s.remove([](const Lesson&l){return l.pair==4;});ok=s.size()==6&&!s.indexed("DB")&&s.indexed("Networks")->room=="303";break;
 case 10:ok=s.descriptions().size()==8&&e.descriptions().empty();break;
 case 11:ok=s.all([](const Lesson&l){return l.pair>0;})&&s.any(early)&&!e.any(early);break;
 }
 if(!ok)std::cerr<<"Test failed\n";return ok?0:1;
}
