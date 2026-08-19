#include "../include/promise_repository.hpp"
#include <cassert>

// ===== Day 16: Repository tests - add, overdue and per-customer lookups =====
int main() {
    PromiseRepository r;
    r.add({"1", "A", "Call", "2026-10-01", "OPEN", 80, 0, false});
    r.add({"2", "B", "Demo", "2026-10-10", "OPEN", 20, 0, false});
    assert(r.all().size() == 2);
    assert(r.overdue("2026-10-07").size() == 1);
    assert(r.forCustomer("B").size() == 1);
}
