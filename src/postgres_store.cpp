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

