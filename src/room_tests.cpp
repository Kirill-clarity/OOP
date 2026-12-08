#include "Lesson.h"
#include <type_traits>
#include <cstdlib>
void check(bool ok) { if (!ok) std::exit(1); }
int main() {
    static_assert(!std::is_convertible_v<std::string, Lesson>);
    { Lesson a; Lesson b{"Math"}; Lesson c{"Physics", "202", 2, 3}; Lesson d{c};
      check(a.isValid() && b.isValid() && c.isValid() && d.isValid());
      check(Lesson::live() == 4); }
    check(Lesson::live() == 0);
    try { Lesson bad{"Math", "101", 0, 1}; return 1; } catch (const std::invalid_argument&) {}
    try { Lesson bad{"", "101", 1, 1}; return 1; } catch (const std::invalid_argument&) {}
    try { Lesson bad{"Math", "101", 1, 9}; return 1; } catch (const std::invalid_argument&) {}
    check(Lesson::live() == 0);
    Teacher t; check(t.isValid());
    try { Teacher bad{""}; return 1; } catch (const std::invalid_argument&) {}
    std::cout << "All tests passed\n";
}
