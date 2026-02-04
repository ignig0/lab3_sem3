#pragma once
#include <string>

struct vertex_data {
    std::string name;
    vertex_data() : name("") {}
    vertex_data(const std::string& n) : name(n) {}
};