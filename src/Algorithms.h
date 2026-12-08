#pragma once
#include "Catalog.h"
#include <iostream>
template<class C,class P> auto findIf(const C& c,P p){for(auto i=c.begin();i!=c.end();++i)if(p(*i))return i;return c.end();}
template<class C,class P> size_t countIf(const C& c,P p){size_t n=0;for(const auto& x:c)if(p(x))++n;return n;}
template<class T> void printValue(const T& x){std::cout<<x;}
template<> inline void printValue<bool>(const bool& x){std::cout<<(x?"yes":"no");}
template<class C> void printAll(const C& c){bool first=true;for(const auto& x:c){if constexpr(std::is_arithmetic_v<typename C::value_type>){if(!first)std::cout<<", ";}printValue(x);if constexpr(!std::is_arithmetic_v<typename C::value_type>)std::cout<<'\n';first=false;}if constexpr(std::is_arithmetic_v<typename C::value_type>)std::cout<<'\n';}
template<class C,class F> auto transformTo(const C& c,F f){Catalog<std::decay_t<decltype(f(*c.begin()))>> r;for(const auto& x:c)r.add(f(x));return r;}
template<class C,class R,class F> R reduce(const C& c,R r,F f){for(const auto& x:c)r=f(r,x);return r;}
