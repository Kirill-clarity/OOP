#pragma once
#include <string>
#include <vector>
#include <stdexcept>
#include <memory>
#include <utility>
class SlotList {
    // Each instance owns its own array; size <= capacity.
    std::string* items_ = nullptr;
    size_t size_ = 0, capacity_ = 0;
public:
    inline static int copies = 0, moves = 0;
    explicit SlotList(size_t n = 0): items_(n ? new std::string[n] : nullptr), capacity_(n) {}
    ~SlotList() { delete[] items_; }
    SlotList(const SlotList& x): SlotList(x.capacity_) {
        for(size_t i=0;i<x.size_;++i) items_[i]=x.items_[i];
        size_=x.size_; ++copies;
    }
    friend void swap(SlotList& a, SlotList& b) noexcept {
        std::swap(a.items_,b.items_); std::swap(a.size_,b.size_); std::swap(a.capacity_,b.capacity_);
    }
    SlotList& operator=(const SlotList& x) { SlotList tmp(x); swap(*this,tmp); return *this; }
#ifdef THROWING_MOVE
    SlotList(SlotList&& x) {
#else
    SlotList(SlotList&& x) noexcept {
#endif
        swap(*this,x); ++moves;
    }
    SlotList& operator=(SlotList&& x) noexcept {
        if(this!=&x) { SlotList tmp; swap(tmp,x); swap(*this,tmp); } return *this;
    }
    void add(const std::string& s) {
        if(size_==capacity_) {
            SlotList tmp(capacity_ ? capacity_*2 : 1);
            for(size_t i=0;i<size_;++i) tmp.items_[i]=items_[i];
            tmp.size_=size_; tmp.items_[tmp.size_++]=s; swap(*this,tmp);
        } else { items_[size_]=s; ++size_; }
    }
    size_t size() const { return size_; }
    std::string& at(size_t i) { if(i>=size_) throw std::out_of_range("slot"); return items_[i]; }
    const std::string& at(size_t i) const { if(i>=size_) throw std::out_of_range("slot"); return items_[i]; }
};
