#pragma once
#include "Lesson.h"
class Lecture final : public Lesson {
    int groups_;
public:
    Lecture(std::string title, std::string room, int day, int groups): Lesson(std::move(title),std::move(room),day), groups_(groups) {}
    int groups() const { return groups_; }
    using Lesson::describe;
    std::string describe() const { return title()+" (lecture)"; }
};
