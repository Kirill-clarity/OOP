#include <iostream>
struct LessonTrace { LessonTrace(){std::cout<<"Lesson ctor\n";} virtual ~LessonTrace(){std::cout<<"Lesson dtor\n";} };
struct LectureTrace: LessonTrace { LectureTrace(){std::cout<<"Lecture ctor\n";} ~LectureTrace(){std::cout<<"Lecture dtor\n";} };
int main(){LectureTrace l;}
