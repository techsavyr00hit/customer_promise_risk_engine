#include "postgres_store.hpp"
#include <pqxx/pqxx>

// ===== Day 23: PostgreSQL connection - open a connection and make sure the schema exists =====
class PostgresStore::Impl {
public:
    pqxx::connection conn;

    explicit Impl(const std::string& uri) : conn(uri) {
        pqxx::work tx(conn);
        tx.exec(
            "CREATE TABLE IF NOT EXISTS promises ("
            " salesforce_id TEXT PRIMARY KEY,"
            " customer TEXT NOT NULL,"
            " description TEXT NOT NULL,"
            " due_date DATE NOT NULL,"
            " customer_value INTEGER NOT NULL CHECK (customer_value BETWEEN 0 AND 100),"
            " missed_count INTEGER NOT NULL CHECK (missed_count >= 0),"
            " rescheduled BOOLEAN NOT NULL DEFAULT FALSE,"
            " status TEXT NOT NULL DEFAULT 'OPEN',"
            " risk_score INTEGER NOT NULL,"
            " risk_level TEXT NOT NULL,"
            " updated_at TIMESTAMPTZ NOT NULL DEFAULT now())");
        tx.commit();
    }
};

PostgresStore::PostgresStore(const std::string& uri) : impl(std::make_unique<Impl>(uri)) {}
PostgresStore::~PostgresStore() = default;

// ===== Day 24: PostgreSQL persistence - parameterized upsert of a promise with its risk =====
void PostgresStore::save(const Promise& p, const RiskResult& r) {
    pqxx::work tx(impl->conn);
    tx.exec_params(
        "INSERT INTO promises (salesforce_id, customer, description, due_date, customer_value,"
        " missed_count, rescheduled, status, risk_score, risk_level, updated_at) "
        "VALUES ($1, $2, $3, $4::date, $5, $6, $7, $8, $9, $10, now()) "
        "ON CONFLICT (salesforce_id) DO UPDATE SET "
        " customer = EXCLUDED.customer,"
        " description = EXCLUDED.description,"
        " due_date = EXCLUDED.due_date,"
        " customer_value = EXCLUDED.customer_value,"
        " missed_count = EXCLUDED.missed_count,"
        " rescheduled = EXCLUDED.rescheduled,"
        " status = EXCLUDED.status,"
        " risk_score = EXCLUDED.risk_score,"
        " risk_level = EXCLUDED.risk_level,"
        " updated_at = now()",
        p.id, p.customer, p.description, p.dueDate, p.customerValue,
        p.missedCount, p.rescheduled, p.status, r.score, r.level);
    tx.commit();
}
