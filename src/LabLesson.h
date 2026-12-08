#pragma once
#include "Lesson.h"
class LabLesson final : public Lesson {
    int capacity_;
public:
    LabLesson(std::string title,std::string room,int day,int capacity): Lesson(std::move(title),std::move(room),day),capacity_(capacity) {}
    int capacity() const { return capacity_; }
    bool fits(int count) const { return count>=0 && count<=capacity_; }
};
class Seminar final : public Lesson {
    std::string topic_;
public:
    Seminar(std::string title,std::string room,int day,std::string topic): Lesson(std::move(title),std::move(room),day),topic_(std::move(topic)) {}
    const std::string& topic() const { return topic_; }
};
