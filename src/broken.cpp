#include <string>
struct Broken { std::string* p=new std::string[2]; ~Broken(){delete[] p;} };
int main(){ Broken a; Broken b=a; }
