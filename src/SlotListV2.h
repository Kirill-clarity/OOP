#pragma once
#include <vector>
#include <string>
class SlotListV2 {
    std::vector<std::string> items_;
public:
    void add(const std::string& s) { items_.push_back(s); }
    size_t size() const { return items_.size(); }
    std::string& at(size_t i) { return items_.at(i); }
    const std::string& at(size_t i) const { return items_.at(i); }
};
