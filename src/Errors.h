#pragma once
#include <stdexcept>
#include <string>
class ScheduleError : public std::runtime_error {
    std::string context_;
public:
    ScheduleError(const std::string& message, const std::string& context): std::runtime_error(message + ": " + context), context_(context) {}
    const std::string& context() const noexcept { return context_; }
};
class InvalidRecord : public ScheduleError { public: explicit InvalidRecord(const std::string& s): ScheduleError("Invalid record", s) {} };
class RoomBusy : public ScheduleError { public: explicit RoomBusy(const std::string& s): ScheduleError("Room busy", s) {} };
class TeacherNotFound : public ScheduleError { public: explicit TeacherNotFound(const std::string& s): ScheduleError("Teacher not found", s) {} };
class LessonNotFound : public ScheduleError { public: explicit LessonNotFound(const std::string& s): ScheduleError("Lesson not found", s) {} };
