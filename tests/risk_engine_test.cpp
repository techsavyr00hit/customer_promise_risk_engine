#include "../include/promise.hpp"
#include <cassert>

// ===== Day 10: Risk scoring tests - critical and low-risk scenarios =====
int main() {
    Promise p{"1", "Acme", "Send quote", "2026-10-01", "OPEN", 90, 1, true};
    auto r = calculateRisk(p, "2026-10-07");
    assert(r.score == 80 && r.level == "CRITICAL");

    Promise q{"2", "Small Co", "Call", "2026-10-10", "OPEN", 20, 0, false};
    auto r2 = calculateRisk(q, "2026-10-07");
    assert(r2.score == 0 && r2.level == "LOW");
}
