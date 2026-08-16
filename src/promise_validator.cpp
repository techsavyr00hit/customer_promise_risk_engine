#include "promise_validator.hpp"
#include <ctime>
#include <sstream>
#include <iomanip>

// ===== Day 12: Input validation - reject incomplete or out-of-range promises =====
ValidationResult validatePromise(const Promise& p) {
    std::vector<std::string> e;
    if (p.id.empty()) e.push_back("missing id");
    if (p.customer.empty()) e.push_back("missing customer");
    if (p.description.empty()) e.push_back("missing description");
    if (p.dueDate.size() != 10) e.push_back("invalid due date");
    if (p.customerValue < 0 || p.customerValue > 100) e.push_back("customer value must be 0-100");
    if (p.missedCount < 0) e.push_back("missed count cannot be negative");
    return {e.empty(), e};
}

