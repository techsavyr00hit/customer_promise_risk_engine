<!-- ===== Day 27: Salesforce setup guide - Connected App, env vars and production advice ===== -->
# Salesforce setup

The connector reads standard Salesforce `Task` records and treats them as customer commitments. Create a Salesforce Connected App and enable OAuth/API access. Set the environment variables shown in `.env.example` and run `./build/promise-risk-engine --sync`.

For production, use Salesforce OAuth/Named Credentials and a secrets manager. Do not store access tokens in source code.
