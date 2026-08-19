#pragma once
#include "promise.hpp"
#include <vector>
#include <algorithm>

class PromiseRepository {
public:
    // ===== Day 14: In-memory repository - store and list promises =====
    void add(const Promise& p) { items.push_back(p); }
    const std::vector<Promise>& all() const { return items; }

    // ===== Day 15: Repository queries - overdue promises and promises per customer =====
    std::vector<Promise> overdue(const std::string& today) const {
        std::vector<Promise> r;
        for (const auto& p : items)
            if (p.dueDate < today && p.status != "COMPLETED") r.push_back(p);
        return r;
    }
    std::vector<Promise> forCustomer(const std::string& name) const {
        std::vector<Promise> r;
        for (const auto& p : items)
            if (p.customer == name) r.push_back(p);
        return r;
    }

private:
    std::vector<Promise> items;
};
