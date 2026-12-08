#pragma once
#include "Errors.h"
#include <vector>
#include <optional>
#include <algorithm>
#include <set>
#include <type_traits>
struct Lesson {
    std::string code, teacher, room;
    int pair;
    Lesson(std::string c, std::string t, std::string r, int p): code(std::move(c)), teacher(std::move(t)), room(std::move(r)), pair(p) {
        if(code.empty()) throw InvalidRecord("empty code");
        if(teacher.empty()) throw InvalidRecord("empty teacher");
        if(room.empty()) throw InvalidRecord("empty room");
        if(pair<1 || pair>8) throw InvalidRecord("pair " + std::to_string(pair));
    }
    bool operator==(const Lesson& b) const { return code==b.code && teacher==b.teacher && room==b.room && pair==b.pair; }
};
class Schedule {
    std::vector<Lesson> lessons_;
    std::set<std::string> teachers_{"Ivanov", "Petrenko", "Shevchenko"};
    void validate(const Lesson& l, const std::vector<Lesson>& data) const {
        Lesson checked(l.code,l.teacher,l.room,l.pair);
        if(!teachers_.count(l.teacher)) throw TeacherNotFound(l.teacher);
        for(const auto& x:data) {
            if(x.code==l.code) throw InvalidRecord("duplicate " + l.code);
            if(x.room==l.room && x.pair==l.pair) throw RoomBusy(l.room + " pair " + std::to_string(l.pair));
        }
    }
public:
    Schedule() = default;
    Schedule(const Schedule&) = default;
    Schedule(Schedule&&) noexcept = default;
    Schedule& operator=(Schedule&&) noexcept = default;
    // Strong guarantee.
    void add(const Lesson& l) { validate(l,lessons_); lessons_.push_back(l); }
    // Strong guarantee: all changes are made on a copy before commit.
    void importBatch(const std::vector<Lesson>& batch) {
        auto copy=lessons_;
        for(const auto& l:batch) { validate(l,copy); copy.push_back(l); }
        lessons_.swap(copy); // commit
    }
    // Strong guarantee: no changes to schedule.
    std::optional<Lesson> find(const std::string& code) const {
        for(const auto& l:lessons_) if(l.code==code) return l;
        return std::nullopt;
    }
    Lesson get(const std::string& code) const { auto l=find(code); if(!l) throw LessonNotFound(code); return *l; }
    // Nothrow getters and swap.
    size_t size() const noexcept { return lessons_.size(); }
    const std::vector<Lesson>& data() const noexcept { return lessons_; }
    void swap(Schedule& other) noexcept { lessons_.swap(other.lessons_); teachers_.swap(other.teachers_); }
};
static_assert(std::is_nothrow_move_constructible<Schedule>::value,"Schedule move must not throw");
static_assert(std::is_nothrow_move_assignable<Schedule>::value,"Schedule move assignment must not throw");
static_assert(noexcept(std::declval<Schedule&>().swap(std::declval<Schedule&>())),"swap must not throw");
