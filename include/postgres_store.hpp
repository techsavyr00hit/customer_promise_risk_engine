#pragma once
#include "promise.hpp"
#include <string>
#include <memory>

// ===== Day 22: PostgreSQL store interface - pimpl keeps libpqxx headers out of the public API =====
class PostgresStore {
public:
    explicit PostgresStore(const std::string& connectionUri);
    ~PostgresStore();
    void save(const Promise&, const RiskResult&);

private:
    class Impl;
    std::unique_ptr<Impl> impl;
};
