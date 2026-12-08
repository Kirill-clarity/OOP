#include "Algorithms.h"
#include "Lesson.h"
#include <sstream>
#include <cstdlib>
int main(int argc,char** argv){if(argc!=2)return 1;Catalog<int> c;int t=std::atoi(argv[1]);bool ok=false;switch(t){case 0:{Catalog<std::string>s;Catalog<Lesson>l;c.add(1);s.add("101");l.add({"OOP","A","101",1});ok=c.size()==1&&s.size()==1&&l.size()==1;break;}case 1:for(int i=0;i<9;++i)c.add(i);ok=c.capacity()==16;break;case 2:{c.add(1);auto d=c;d.at(0)=2;ok=c.at(0)==1;break;}case 3:{c.add(1);auto d=std::move(c);ok=c.empty()&&d.size()==1;break;}case 4:{c.add(1);c.add(2);int sum=0;for(int x:c)sum+=x;ok=sum==3;break;}case 5:c.add(1);ok=findIf(c,[](int x){return x==2;})==c.end();break;case 6:ok=reduce(c,7,[](int a,int b){return a+b;})==7;break;case 7:{std::ostringstream s;auto* old=std::cout.rdbuf(s.rdbuf());printValue(true);std::cout.rdbuf(old);ok=s.str()=="yes";break;}case 8:try{c.at(5);}catch(const std::out_of_range&){ok=true;}break;}return ok?0:1;}
