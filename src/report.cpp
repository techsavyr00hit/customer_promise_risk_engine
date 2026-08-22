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

// ===== Day 19: Recommended actions - advice text for each severity level =====
std::string severityAdvice(const RiskResult& r) {
    if (r.level == "CRITICAL") return "Escalate immediately and contact the customer.";
    if (r.level == "HIGH") return "Create a same-day follow-up.";
    if (r.level == "MEDIUM") return "Review before the due date.";
    return "No immediate action required.";
}

// ===== Day 20: JSON report - machine-readable output with score, advice and breakdown =====
std::string jsonReport(const Promise& p, const RiskResult& r, const RiskBreakdown& b) {
    json j = {
        {"id", p.id},
        {"customer", p.customer},
        {"description", p.description},
        {"dueDate", p.dueDate},
        {"score", r.score},
        {"level", r.level},
        {"advice", severityAdvice(r)},
        {"breakdown", {
            {"overdue", b.overdue},
            {"dueSoon", b.dueSoon},
            {"customerValue", b.value},
            {"missed", b.missed},
            {"rescheduled", b.rescheduled}}}};
    return j.dump(2);
}
