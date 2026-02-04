#pragma once

template<typename T1, typename T2>
class pair {
private:
    T1 _first;
    T2 _second;
public:
    pair() = default;
    pair(const T1& f, const T2& s) : _first(f), _second(s) {}
    
    const T1& first() const { return _first; }
    T1& first() { return _first; }
    const T2& second() const { return _second; }
    T2& second() { return _second; }
};