# Numoneta Historical Restitution (HRR)

Numoneta-only Profundus module. Experimental engineering; no production claim approval or issuance is implemented or authorised.

The adopted revival boundary is block 175168 of the original AMLToken precursor ledger. This is an explicit revival boundary, not proof that no later historical blocks existed. Subsequent evidence must never automatically replace the adopted ledger.

The approved Profundus monetary policy is a 555,000,000 NUMT absolute lifetime issuance cap, including a 255,000,000 NUMT Historical Restitution Reserve (HRR). The ordinary issuance ceiling is 300,000,000 NUMT, including all historical issuance. The original block-1 allocation was 145,000,000; the operator-supplied NUMT-AUDIT-01 UTXO reconciliation supports historical ordinary issuance of 145,000,000.17516700 NUMT and remaining ordinary issuance headroom of 154,999,999.82483300 NUMT, excluding the unspendable genesis output. Native transaction-level audit remains a release gate.

The HRR is an indefinite, unissued conditional allowance, not a premine, wallet balance, treasury asset or circulating supply. Zero reserve coins are created at launch. Only proven, uncompensated claims may activate the precise amount owed:
- **HRR-A:** authenticated AMLToken history beyond the adopted tip at height 175168.
- **HRR-B:** authenticated AMLToken-to-AML Bitcoin swap/migration entitlement, subject to proof of actual surrender or conversion, ownership or entitlement, and absence of duplicate recovery. A promised swap or loss of market value alone does not qualify.

Unused allowance never enters circulation, never expires or reverts to mining or treasury, is never replenished and cannot be reassigned. If no claim succeeds, maximum eventual issuance is 300,000,000 NUMT; partial claims increase that ceiling only by the amount actually issued, up to 555,000,000. Actual issuance may be lower. No additional developer premine. Publish actual cumulative ordinary issuance, actual restitution issuance and remaining conditional allowance separately from circulating supply. No price or liquidity is promised.

This is an approved project policy, not activated consensus. Evidence/provenance, eligibility, migration verification, unified entitlement registry and cross-category deduplication, oversubscription, activation, and native consensus enforcement require implementation, public review and qualification before any issuance.

Restitution outputs are ineligible for Numoneta's selective staking. Their transfers cannot create staking eligibility. The ordinary issuance and staking rules belong to Numoneta Core, not this module. The reference code is not production consensus.

See [protocol foundation](docs/PROTOCOL.md). The C++17 reference library checks chain identity and integer accounting bounds only. It deliberately cannot validate claims, authenticate historical blocks, verify ownership, or create coins. Do not use it as a consensus implementation.

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

MIT; see LICENSE. Numoneta is the sole intended integration.
