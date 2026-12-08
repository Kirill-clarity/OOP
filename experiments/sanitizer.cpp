#include <memory>
struct Base {
#ifdef BROKEN
 ~Base()=default;
#else
 virtual ~Base()=default;
#endif
 virtual void f(){} };
struct Derived:Base {std::unique_ptr<int[]> data=std::make_unique<int[]>(100);};
int main(){std::unique_ptr<Base> p=std::make_unique<Derived>();}
