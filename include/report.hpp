#pragma once
#include "promise.hpp"
#include <string>
#include <vector>

// ===== Day 17: Explainability interface - per-factor breakdown, JSON report and advice =====
struct RiskBreakdown {
    int overdue = 0, dueSoon = 0, value = 0, missed = 0, rescheduled = 0, total = 0;
};
RiskBreakdown breakdown(const Promise&, const std::string&);
std::string jsonReport(const Promise&, const RiskResult&, const RiskBreakdown&);
std::string severityAdvice(const RiskResult&);
