#include "risk_engine.hpp"
#include <sstream>

// ===== Day 7: Batch evaluation - score every promise for a given day =====
std::vector<RiskResult> RiskEngine::evaluate(const std::vector<Promise>& p, const std::string& d) const {
    std::vector<RiskResult> r;
    for (const auto& x : p) r.push_back(calculateRisk(x, d));
    return r;
}

// ===== Day 8: Text report line and high-risk filtering =====
std::string RiskEngine::report(const Promise& p, const RiskResult& r) {
    std::ostringstream o;
    o << p.customer << " | " << p.description << " | due " << p.dueDate
      << " | score " << r.score << " | " << r.level;
    return o.str();
}

std::vector<size_t> RiskEngine::highRisk(const std::vector<Promise>& p, const std::string& d, int t) const {
    auto r = evaluate(p, d);
    std::vector<size_t> out;
    for (size_t i = 0; i < r.size(); ++i)
        if (r[i].score >= t) out.push_back(i);
    return out;
}

// ===== Day 9: Portfolio summary - count promises per risk level =====
std::map<std::string, int> RiskEngine::summary(const std::vector<Promise>& p, const std::string& d) const {
    auto r = evaluate(p, d);
    std::map<std::string, int> s{{"LOW", 0}, {"MEDIUM", 0}, {"HIGH", 0}, {"CRITICAL", 0}};
    for (auto& x : r) ++s[x.level];
    return s;
}
