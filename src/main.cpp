#include "promise.hpp"
#include "postgres_store.hpp"
#include "salesforce.hpp"
#include "risk_engine.hpp"
#include "promise_validator.hpp"
#include "report.hpp"
#include <cstdlib>
#include <iostream>
#include <stdexcept>

// ===== Day 28: CLI foundations - environment helper and built-in demo data =====
static std::string env(const char* n, const std::string& f = "") {
    auto* v = std::getenv(n);
    return v ? v : f;
}

static std::vector<Promise> demo() {
    return {
        {"P1", "Acme Industries", "Send quotation", "2026-10-05", "OVERDUE", 90, 1, true},
        {"P2", "Globex Corporation", "Arrange technical demo", "2026-10-08", "OPEN", 85, 0, false},
        {"P3", "Initech", "Send security document", "2026-10-07", "OPEN", 40, 0, false},
        {"P4", "Umbrella Systems", "Call procurement team", "2026-10-12", "OPEN", 95, 2, true}};
}

int main(int argc, char** argv) {
    // ===== Day 29: Data loading - connect to PostgreSQL and choose demo data or Salesforce --sync =====
    auto today = env("TODAY", "2026-10-07");
    PostgresStore store(env("POSTGRES_URI", "postgresql://promise_user:promise_pass@localhost:5432/promise_risk"));
    std::vector<Promise> ps;
    if (argc > 1 && std::string(argv[1]) == "--sync") {
        if (env("SALESFORCE_ENABLED") != "true")
            throw std::runtime_error("Set SALESFORCE_ENABLED=true first");
        SalesforceClient sf(env("SALESFORCE_INSTANCE_URL"), env("SALESFORCE_ACCESS_TOKEN"),
                            env("SALESFORCE_API_VERSION", "v61.0"));
        ps = sf.fetchPromises();
    } else {
        ps = demo();
    }

    // ===== Day 29: Pipeline - score, validate, persist and print the risk report =====
    RiskEngine e;
    auto rs = e.evaluate(ps, today);
    std::cout << "\nCustomer Promise Risk Report\n============================\n";
    for (size_t i = 0; i < ps.size(); ++i) {
        auto v = validatePromise(ps[i]);
        if (!v.valid) {
            std::cerr << "Invalid promise " << ps[i].id << "\n";
            continue;
        }
        store.save(ps[i], rs[i]);
        auto b = breakdown(ps[i], today);
        std::cout << e.report(ps[i], rs[i]) << "\n";
        std::cout << jsonReport(ps[i], rs[i], b) << "\n";
    }
    return 0;
}
