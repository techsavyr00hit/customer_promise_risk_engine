-- ===== Day 21: Database schema - promises table with risk columns and lookup indexes =====
CREATE TABLE IF NOT EXISTS promises (
    salesforce_id   TEXT PRIMARY KEY,
    customer        TEXT        NOT NULL,
    description     TEXT        NOT NULL,
    due_date        DATE        NOT NULL,
    customer_value  INTEGER     NOT NULL CHECK (customer_value BETWEEN 0 AND 100),
    missed_count    INTEGER     NOT NULL CHECK (missed_count >= 0),
    rescheduled     BOOLEAN     NOT NULL DEFAULT FALSE,
    status          TEXT        NOT NULL DEFAULT 'OPEN',
    risk_score      INTEGER     NOT NULL,
    risk_level      TEXT        NOT NULL,
    updated_at      TIMESTAMPTZ NOT NULL DEFAULT now()
);

CREATE INDEX IF NOT EXISTS idx_promises_risk_level ON promises (risk_level);
CREATE INDEX IF NOT EXISTS idx_promises_due_date   ON promises (due_date);
