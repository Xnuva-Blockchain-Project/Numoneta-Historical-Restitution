# HRR protocol foundation — draft 2

## Fixed policy
Genesis: 00000000230d6b389555e80e4523a32343531448ddd15fbc29c0fdc11dbb1538
Adopted height: 175168
Adopted hash: 000000008be329b7f5186e61c86367ece62db781374cc7c4fee46ba296b40025

Historical consensus, balances and ownership through this boundary remain unchanged. Later data is evidence only. No private reserve keys, pre-created reserve outputs, privileged beneficiary or discretionary developer issuance. No expiry for legitimate claims subject to reserve availability. No reassignment of unused allowance.

## Accounting
All amounts in integer atomic units (candidate precision eight decimal places, verify against legacy source before consensus use). Let C=555 million coins, R=255 million coins, O=C-R=300 million coins. Historical ordinary issuance must be independently audited and included in O. Track ordinary issuance and restitution issuance separately; do not derive entitlement from current circulating supply or UTXO balance. Reject negative values, out-of-range totals, overflow, and any crossing of either ceiling. Burns and transaction fees do not replenish the allowance. The reference arithmetic is not a mint or transaction validator.

## Approved reserve and eligibility
The approved Profundus monetary policy is a 555,000,000 NUMT absolute lifetime issuance cap, including a 255,000,000 NUMT Historical Restitution Reserve (HRR). The ordinary issuance ceiling is 300,000,000 NUMT, including all historical issuance. The original block-1 allocation was 145,000,000; the operator-supplied NUMT-AUDIT-01 UTXO reconciliation supports historical ordinary issuance of 145,000,000.17516700 NUMT and remaining ordinary issuance headroom of 154,999,999.82483300 NUMT, excluding the unspendable genesis output. Native transaction-level audit remains a release gate.

The HRR is an indefinite, unissued conditional allowance, not a premine, wallet balance, treasury asset or circulating supply. Zero reserve coins are created at launch. Only proven, uncompensated claims may activate the precise amount owed:
- **HRR-A:** authenticated AMLToken history beyond the adopted tip at height 175168.
- **HRR-B:** authenticated AMLToken-to-AML Bitcoin swap/migration entitlement, subject to proof of actual surrender or conversion, ownership or entitlement, and absence of duplicate recovery. A promised swap or loss of market value alone does not qualify.

Unused allowance never enters circulation, never expires or reverts to mining or treasury, is never replenished and cannot be reassigned. If no claim succeeds, maximum eventual issuance is 300,000,000 NUMT; partial claims increase that ceiling only by the amount actually issued, up to 555,000,000. Actual issuance may be lower. No additional developer premine. Publish actual cumulative ordinary issuance, actual restitution issuance and remaining conditional allowance separately from circulating supply. No price or liquidity is promised.

This is an approved project policy, not activated consensus. Evidence/provenance, eligibility, migration verification, unified entitlement registry and cross-category deduplication, oversubscription, activation, and native consensus enforcement require implementation, public review and qualification before any issuance.

## HRR-02: evidence
Archive raw evidence with content digests, provenance and immutable ancestry. Verify original serialization, PoW, difficulty, timestamps and every contextual consensus rule by full replay from authenticated history. PoW and timestamps alone cannot establish that blocks predate the revival: post-revival legacy mining can fabricate apparent history. Require an agreed externally corroborated historical-evidence acceptance policy; conflicting candidate histories require a deterministic, publicly specified resolution. Until that exists, fail closed. No remote evidence fetch in consensus validation. Publish accepted evidence commitments and make required data available to independent validators.

## HRR-03: proof of ownership
Wallet signs locally; never upload keys, wallet.dat, passwords or seed phrases. Candidate canonical signing commitment must bind domain/version, original genesis, adopted hash, accepted evidence commitment, historical entitlement identifier(s), recipient script, claim amount and applicable network. Define script-aware authorization for historical output types, including multisig; a generic message signature is not sufficient for every script. Reject unsupported scripts until qualified. Final serialization, signature primitives and malleability rules are pending. A signed claim alone cannot establish historical entitlement. Migration claims may require verifiable exchange or migration records and alternative entitlement proofs where the original keys were surrendered or unavailable; no private material should be published. Exact acceptance and privacy rules remain unresolved.

## HRR-04: reconciliation
Compare authenticated boundary and accepted historical states by transaction/outpoint ancestry, not by a current wallet balance or address delta alone. Track displaced spends, retained originals, historical coinbase entitlements, double claims and competing branches. If an old sender retained or spent boundary coins on Numoneta, later receiver compensation can duplicate economic ownership. Do not automatically compensate either party or confiscate adopted-chain funds. Specify policy and accepted entitlement commitments before enabling any such claim. Record canonical entitlement IDs independent of recipient and claim signature; account for split/merged entitlements. No compensation where unresolved. For HRR-B, authenticate the migration programme, actual surrendered assets and recipient entitlement; reconcile recoveries on both ledgers and across both HRR claim categories. Never count the same underlying entitlement twice. Neither a swap announcement nor a receipt alone authorises issuance.

## Staking boundary
Restitution issuance carries zero staking-eligible value. An approved claim must never grant staking weight through issuance, transfer, splitting, merging or fee recycling. Numoneta Core enforces this invariant in its selective staking adapter. The HRR module remains separate from the shared PoS engine.

## Later batches
Define replay-safe on-chain registry, deterministic reserve exhaustion/allocation policy, approval and dispute resolution without unilateral administrator power, chainstate undo/reorg invariants, wallet/RPC and public verification. Explicitly resolve historical cutoff/provenance standard, claim allocation under oversubscription, activation and accounting rules. Test malformed evidence, signature replay, recipient substitution, forged legacy mining, double claims, reorgs and supply boundary conditions.

Production issuance is disabled. A full security review, native Numoneta integration, historical replay and Golden Standard qualification are mandatory.
