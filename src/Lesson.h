#pragma once
#include <string>
#include <iostream>
#include <utility>
class Lesson {
    std::string title_, room_;
    int day_;
protected:
    Lesson(std::string title, std::string room, int day): title_(std::move(title)), room_(std::move(room)), day_(day) {}
public:
    virtual ~Lesson() = default;
    const std::string& title() const { return title_; }
    const std::string& room() const { return room_; }
    int day() const { return day_; }
    std::string describe() const { return title_; }
    std::string describe(int width) const { auto s=title_; if(width>0 && s.size()<static_cast<unsigned>(width)) s.resize(width,' '); return s; }
};
inline void printCard(const Lesson& l) { std::cout << l.title() << " | " << l.room() << " | day " << l.day() << '\n'; }
