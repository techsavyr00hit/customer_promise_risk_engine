#include "report.hpp"
#include "promise_validator.hpp"
#include <nlohmann/json.hpp>
using json = nlohmann::json;

// ===== Day 18: Score breakdown - show how many points each factor contributed =====
RiskBreakdown breakdown(const Promise& p, const std::string& today) {
    RiskBreakdown b;
    if (p.dueDate < today) b.overdue = 40;
    else if (daysBetween(today, p.dueDate) <= 1) b.dueSoon = 20;
    if (p.customerValue >= 80) b.value = 15;
    if (p.missedCount > 0) b.missed = 15;
    if (p.rescheduled) b.rescheduled = 10;
    b.total = b.overdue + b.dueSoon + b.value + b.missed + b.rescheduled;
    return b;
}

