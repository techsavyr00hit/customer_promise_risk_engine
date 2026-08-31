<!-- ===== Day 30: Architecture docs - data flow from Salesforce to PostgreSQL and reports ===== -->
# Architecture

```text
Salesforce Tasks -> C++ SalesforceClient -> Promise objects -> RiskEngine -> PostgreSQL
                                                     |
                                                     +-> risk report
```

PostgreSQL stores promise records and their calculated risk in a `promises` table (see `db/schema.sql`), keyed by the Salesforce id and upserted on every run, so historical scoring can be added later. The scoring rules are deliberately simple and explainable for the first version.
