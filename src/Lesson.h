#pragma once
#include <string>
#include <ostream>
struct Lesson {std::string code,teacher,room;int pair;};
inline std::ostream& operator<<(std::ostream& o,const Lesson& l){return o<<l.code<<" | "<<l.teacher<<" | "<<l.room<<" | pair "<<l.pair;}
