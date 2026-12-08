#pragma once
#include "Lesson.h"
#include <algorithm>
#include <vector>
#include <map>
#include <optional>
#include <numeric>
#include <iterator>
#include <sstream>
#include <stdexcept>
class Schedule {
    std::vector<Lesson> items_;
    std::map<std::string, std::size_t> index_;
    void rebuild() {
        index_.clear();
        std::for_each(items_.begin(), items_.end(), [this](const Lesson& l) {
            index_.emplace(l.code, &l - items_.data());
        });
    }
public:
    void reserve(std::size_t n) { items_.reserve(n); }
    void add(const Lesson& l) {
        if (index_.count(l.code)) throw std::invalid_argument("Duplicate code");
        items_.push_back(l);
        index_.emplace(l.code, items_.size()-1);
    }
    std::size_t size() const { return items_.size(); }
    bool empty() const { return items_.empty(); }
    const Lesson& at(std::size_t i) const { return items_.at(i); }
    auto begin() const { return items_.begin(); }
    auto end() const { return items_.end(); }
    std::optional<Lesson> find(const std::string& code) const {
        auto it = std::find_if(begin(), end(), [&](const Lesson& l){return l.code == code;});
        if (it == end()) return std::nullopt;
        return *it;
    }
    std::optional<Lesson> indexed(const std::string& code) const {
        auto it = index_.find(code);
        if (it == index_.end()) return std::nullopt;
        return items_[it->second];
    }
    template<class P> auto filter(P pred) const {
        std::vector<Lesson> result;
        std::copy_if(begin(), end(), std::back_inserter(result), pred);
        return result;
    }
    template<class C> auto sorted(C cmp, bool stable=false) const {
        auto result = items_;
        if (stable) std::stable_sort(result.begin(), result.end(), cmp);
        else std::sort(result.begin(), result.end(), cmp);
        return result;
    }
    template<class P> auto count(P pred) const { return std::count_if(begin(),end(),pred); }
    template<class P> bool all(P pred) const { return std::all_of(begin(),end(),pred); }
    template<class P> bool any(P pred) const { return std::any_of(begin(),end(),pred); }
    int workload() const { return std::accumulate(begin(),end(),0,[](int sum,const Lesson&){return sum+90;}); }
    auto descriptions() const {
        std::vector<std::string> result;
        std::transform(begin(),end(),std::back_inserter(result),[](const Lesson& l){std::ostringstream s;s<<l;return s.str();});
        return result;
    }
    auto grouped() const {
        std::map<std::string,std::vector<Lesson>> result;
        std::for_each(begin(),end(),[&](const Lesson& l){result[l.teacher].push_back(l);});
        return result;
    }
    template<class P> void remove(P pred) {
        items_.erase(std::remove_if(items_.begin(),items_.end(),pred),items_.end());
        rebuild();
    }
};
inline Schedule sample() {
    Schedule s; s.reserve(8);
    for (const Lesson& l : std::vector<Lesson>{{"OOP","Ivanov","101",2},{"Math","Petrenko","202",1},{"Physics","Ivanov","303",2},{"English","Shevchenko","101",3},{"DB","Petrenko","202",4},{"Web","Ivanov","101",1},{"Networks","Shevchenko","303",3},{"History","Petrenko","202",4}}) s.add(l);
    return s;
}
