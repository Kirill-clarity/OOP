#include <iostream>
struct Base { int id=1; Base(){std::cout<<"Base ctor\n";} };
#ifdef NONVIRTUAL
struct A: Base {};
struct B: Base {};
#else
struct A: virtual Base {};
struct B: virtual Base {};
#endif
struct Combined: A,B {};
int main(){ Combined c; std::cout<<"size="<<sizeof(c)<<'\n';
#ifdef AMBIGUOUS
std::cout<<c.id; Base* p=&c; (void)p;
#elif !defined(NONVIRTUAL)
Base* p=&c; std::cout<<p->id<<'\n';
#endif
}
