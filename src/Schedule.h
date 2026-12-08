#pragma once
#include "Lesson.h"
#include <memory>
#include <vector>
#include <stdexcept>
class Schedule {
    std::vector<std::unique_ptr<Lesson>> lessons_;
public:
    void add(std::unique_ptr<Lesson> l) { if(!l) throw std::invalid_argument("null lesson"); lessons_.push_back(std::move(l)); }
    size_t size() const { return lessons_.size(); }
    const Lesson& at(size_t i) const { return *lessons_.at(i); }
    std::vector<const Lesson*> byDay(int day) const { std::vector<const Lesson*> result; for(auto& l:lessons_) if(l->day()==day) result.push_back(l.get()); return result; }
};
struct Booking { std::string teacher; const Lesson& lesson; };
