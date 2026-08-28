#pragma once
#include "promise.hpp"
#include <string>
#include <vector>

// ===== Day 26: Salesforce client interface - fetch promises and create follow-up tasks =====
class SalesforceClient {
public:
    SalesforceClient(std::string, std::string, std::string);
    std::vector<Promise> fetchPromises();
    bool createFollowUpTask(const Promise&, const std::string&);

private:
    std::string base, token, version;
};
