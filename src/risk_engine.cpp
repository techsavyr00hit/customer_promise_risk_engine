#include "risk_engine.hpp"
#include <sstream>

// ===== Day 7: Batch evaluation - score every promise for a given day =====
std::vector<RiskResult> RiskEngine::evaluate(const std::vector<Promise>& p, const std::string& d) const {
    std::vector<RiskResult> r;
    for (const auto& x : p) r.push_back(calculateRisk(x, d));
    return r;
}

