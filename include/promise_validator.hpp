#pragma once
#include "promise.hpp"
#include <string>
#include <vector>

// ===== Day 11: Validation interface - result type and validatePromise declaration =====
struct ValidationResult {
    bool valid;
    std::vector<std::string> errors;
};
ValidationResult validatePromise(const Promise& p);

// ===== Day 13: Date helper declaration - days between two ISO dates =====
int daysBetween(const std::string& from, const std::string& to);
