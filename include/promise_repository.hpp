#pragma once
#include "promise.hpp"
#include <vector>
#include <algorithm>

class PromiseRepository {
public:
    // ===== Day 14: In-memory repository - store and list promises =====
    void add(const Promise& p) { items.push_back(p); }
    const std::vector<Promise>& all() const { return items; }

private:
    std::vector<Promise> items;
};
