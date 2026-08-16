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

