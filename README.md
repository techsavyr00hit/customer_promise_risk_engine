<!-- ===== Day 2: Project vision - README intro, stack, idea and risk rules ===== -->
# Customer Promise Risk Engine

A small C++ CRM intelligence project that detects customer commitments that are likely to be missed.

## Stack
- C++17
- PostgreSQL + libpqxx
- cpr HTTP client
- nlohmann/json
- Salesforce REST API
- CMake

## Idea
Salespeople make commitments such as sending quotations, arranging demos, or calling customers. Salesforce records the activity, but a commitment can still become overdue. This engine turns those commitments into an explainable risk score.

## Risk rules
- Overdue: +40
- Due today: +20
- High-value customer: +15
- Previous missed promises: +15
- Rescheduled: +10

Scores: 0-29 LOW, 30-59 MEDIUM, 60-79 HIGH, 80+ CRITICAL.

<!-- ===== Day 30: Final polish - run instructions, Salesforce mode and future roadmap ===== -->
## Run
```bash
docker compose up -d   # starts PostgreSQL and creates the schema
cmake -S . -B build
cmake --build build
./build/promise-risk-engine
```

Demo data is used by default. Salesforce mode:
```bash
export SALESFORCE_ENABLED=true
export SALESFORCE_INSTANCE_URL=https://your-domain.my.salesforce.com
export SALESFORCE_ACCESS_TOKEN=YOUR_TOKEN
./build/promise-risk-engine --sync
```

Never commit Salesforce tokens. Use OAuth/Connected Apps and secret management for deployment.

## Inspect stored results
```bash
docker exec -it promise-risk-postgres psql -U promise_user -d promise_risk \
  -c "SELECT customer, due_date, risk_score, risk_level FROM promises ORDER BY risk_score DESC;"
```

## Future extensions
Rep reliability, SLA-aware scoring, historical risk trends, automatic Salesforce escalation tasks, calendar/email integration, and ML-based missed-promise prediction.
