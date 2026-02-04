#pragma once
#include <cstddef>

struct id {
    size_t v{0};
    id() = default;
    id(size_t x) : v(x) {}
    bool operator==(const id& other) const { return v == other.v; }
    bool operator!=(const id& other) const { return v != other.v; }
    id operator++(int) { id temp = *this; v++; return temp; }
};

using vertex_id = id;
