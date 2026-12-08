#pragma once
#include <memory>
#include <type_traits>
#include <stdexcept>
#include <utility>
#include <cstddef>
template<class T> class Catalog {
 static_assert(std::is_copy_constructible_v<T> || std::is_move_constructible_v<T>, "Catalog<T>: T must be copyable or movable");
 std::allocator<T> a; T* data_=nullptr; size_t size_=0, capacity_=0;
 void release(){while(size_) std::destroy_at(data_+--size_); if(data_) a.deallocate(data_,capacity_); data_=nullptr; capacity_=0;}
 void grow(){size_t n=capacity_?capacity_*2:4; T* p=a.allocate(n); size_t i=0; try{for(;i<size_;++i) std::allocator_traits<decltype(a)>::construct(a,p+i,std::move_if_noexcept(data_[i]));}catch(...){while(i) std::destroy_at(p+--i);a.deallocate(p,n);throw;} size_t old=size_; release();data_=p;size_=old;capacity_=n;}
public:
 using value_type=T; using iterator=T*; using const_iterator=const T*;
 Catalog()=default; ~Catalog(){release();}
 Catalog(const Catalog& o){try{for(const auto& x:o)add(x);}catch(...){release();throw;}}
 Catalog(Catalog&& o) noexcept {swap(o);}
 Catalog& operator=(const Catalog& o){if(this!=&o){Catalog tmp(o);swap(tmp);}return *this;}
 Catalog& operator=(Catalog&& o) noexcept {if(this!=&o){release();swap(o);}return *this;}
 void swap(Catalog& o) noexcept {std::swap(data_,o.data_);std::swap(size_,o.size_);std::swap(capacity_,o.capacity_);}
 void add(T x){if(size_==capacity_)grow();std::allocator_traits<decltype(a)>::construct(a,data_+size_,std::move_if_noexcept(x));++size_;}
 size_t size()const{return size_;} size_t capacity()const{return capacity_;} bool empty()const{return !size_;}
 T& at(size_t i){if(i>=size_)throw std::out_of_range("index");return data_[i];} const T& at(size_t i)const{if(i>=size_)throw std::out_of_range("index");return data_[i];}
 iterator begin(){return data_;} iterator end(){return size_?data_+size_:data_;} const_iterator begin()const{return data_;} const_iterator end()const{return size_?data_+size_:data_;}
};
