#include "../src/Catalog.h"
struct Invalid {Invalid()=default;Invalid(const Invalid&)=delete;Invalid(Invalid&&)=delete;};
Catalog<Invalid> invalid;
