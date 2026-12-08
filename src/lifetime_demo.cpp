#include "Lesson.h"
#include <memory>
#include <vector>
static Lesson global{"Global"};
void localStatic() { static Lesson local{"Local static"}; }
int main(int argc, char** argv) {
    std::clog << "--- start main ---\n";
    Lesson automatic{"Automatic"};
    { Lesson inner{"Inner"}; }
    localStatic();
    std::unique_ptr<Lesson> fixed;
    if (argc > 1 && std::string(argv[1]) == "--leak") {
        (void)new Lesson{"Forgotten"};
    } else { fixed = std::make_unique<Lesson>("Forgotten"); }
    auto owned = std::make_unique<Lesson>("Owned");
    std::vector<Lesson> lessons;
    lessons.reserve(2);
    lessons.emplace_back("Vector");
    Teacher teacher{"Teacher"};
    std::clog << "--- end main ---\n";
}
