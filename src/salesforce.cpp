#include "salesforce.hpp"
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>
#include <stdexcept>
using json = nlohmann::json;

// ===== Day 26: Salesforce read - query Task records and map them to Promise objects =====
SalesforceClient::SalesforceClient(std::string u, std::string t, std::string v)
    : base(std::move(u)), token(std::move(t)), version(std::move(v)) {}

std::vector<Promise> SalesforceClient::fetchPromises() {
    std::string q = "SELECT Id,Subject,ActivityDate,Description,Status,WhatId FROM Task WHERE ActivityDate != null LIMIT 500";
    auto r = cpr::Get(cpr::Url{base + "/services/data/" + version + "/query"},
                      cpr::Parameters{{"q", q}},
                      cpr::Header{{"Authorization", "Bearer " + token}});
    if (r.status_code < 200 || r.status_code >= 300)
        throw std::runtime_error("Salesforce query failed: " + std::to_string(r.status_code));

    auto b = json::parse(r.text);
    std::vector<Promise> out;
    for (auto& x : b["records"]) {
        Promise p;
        p.id = x.value("Id", "");
        p.customer = x.value("WhatId", "Unknown");
        p.description = x.value("Subject", "Customer commitment");
        p.dueDate = x.value("ActivityDate", "");
        p.status = x.value("Status", "OPEN");
        if (p.status == "Completed") p.status = "COMPLETED";
        out.push_back(p);
    }
    return out;
}

