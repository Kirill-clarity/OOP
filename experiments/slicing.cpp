#include <iostream>
struct Base { virtual ~Base()=default; virtual const char* describe() const {return "Base";} };
struct Derived:Base {const char* describe() const override{return "Derived";}};
void byValue(Base b){std::cout<<b.describe()<<'\n';}
int main(){Derived d; Base& r=d; std::cout<<r.describe()<<'\n';byValue(d);}
