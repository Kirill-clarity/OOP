#pragma once
#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <iostream>
#include <utility>
class Lesson {
protected:
    std::string name;
public:
    explicit Lesson(std::string n): name(std::move(n)) {}
    virtual ~Lesson() = default;
    virtual std::string describe() const = 0;
    virtual int duration() const = 0;
    virtual int capacity() const = 0;
    virtual Lesson* clone() const = 0;
};
class Lecture final: public Lesson {
public:
    using Lesson::Lesson;
    std::string describe() const override { return name + " (lecture)"; }
    int duration() const override { return 90; }
    int capacity() const override { return 120; }
    Lecture* clone() const override { return new Lecture(*this); }
};
class LabLesson final: public Lesson {
    int seats;
public:
    LabLesson(std::string n,int s): Lesson(std::move(n)),seats(s) {}
    std::string describe() const override { return name + " (lab)"; }
    int duration() const override { return 120; }
    int capacity() const override { return seats; }
    LabLesson* clone() const override { return new LabLesson(*this); }
};
class Schedule {
    std::vector<std::unique_ptr<Lesson>> items;
public:
    void add(std::unique_ptr<Lesson> p) { if(p) items.push_back(std::move(p)); }
    void print() const { for(const auto& p:items) std::cout << p->describe() << " | " << p->duration() << " min | seats: " << p->capacity() << '\n'; }
    int totalDuration() const { int sum=0; for(const auto& p:items) sum+=p->duration(); return sum; }
    const Lesson* longest() const { const Lesson* best=nullptr; for(const auto& p:items) if(!best || p->duration()>best->duration()) best=p.get(); return best; }
    std::vector<std::string> filter(const std::function<bool(const Lesson&)>& pred) const { std::vector<std::string> result; for(const auto& p:items) if(pred(*p)) result.push_back(p->describe()); return result; }
    void clear() { items.clear(); }
};
inline void printItem(const Lesson& p) { std::cout << p.describe() << " | " << p.duration() << " min\n"; }
