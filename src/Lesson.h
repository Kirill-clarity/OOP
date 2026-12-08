#pragma once
#include <string>
#include <iostream>
#include <stdexcept>
#include <utility>
// Invariant: nonempty subject and room, day 1..7, period 1..8.
class Lesson {
    std::string subject_;
    const std::string room_;
    int day_ = 1;
    int period_ = 1;
    inline static int live_ = 0;
public:
    Lesson() : Lesson("Unknown") {}
    explicit Lesson(std::string subject) : Lesson(std::move(subject), "101", 1, 1) {}
    Lesson(std::string subject, std::string room, int day, int period)
        : subject_(std::move(subject)), room_(std::move(room)), day_(day), period_(period) {
        if (!isValid()) throw std::invalid_argument("Invalid lesson");
        std::clog << "ctor " << subject_ << " live=" << ++live_ << '\n';
    }
    Lesson(const Lesson& other) : Lesson(other.subject_, other.room_, other.day_, other.period_) {}
    ~Lesson() noexcept { std::clog << "dtor " << subject_ << " live=" << --live_ << '\n'; }
    bool isValid() const { return !subject_.empty() && !room_.empty() && day_ >= 1 && day_ <= 7 && period_ >= 1 && period_ <= 8; }
    static int live() { return live_; }
};
// Invariant: teacher name is not empty.
class Teacher {
    std::string name_;
public:
    Teacher() : Teacher("Unknown") {}
    explicit Teacher(std::string name) : name_(std::move(name)) {
        if (!isValid()) throw std::invalid_argument("Empty teacher name");
    }
    bool isValid() const { return !name_.empty(); }
};
