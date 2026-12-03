# HRR protocol foundation — draft 0

## Fixed policy
Genesis: 00000000230d6b389555e80e4523a32343531448ddd15fbc29c0fdc11dbb1538
Adopted height: 175168
Adopted hash: 000000008be329b7f5186e61c86367ece62db781374cc7c4fee46ba296b40025

Historical consensus, balances and ownership through this boundary remain unchanged. Later data is evidence only. No private reserve keys, pre-created reserve outputs, privileged beneficiary or discretionary developer issuance. No expiry for legitimate claims subject to reserve availability. No reassignment of unused allowance.

## Accounting
All amounts in integer atomic units (candidate precision eight decimal places, verify against legacy source before consensus use). Let C=500 million coins, R=approved reserve (not yet selected), O=C-R. Historical ordinary issuance must be independently audited and included in O. Track ordinary issuance and restitution issuance separately; do not derive entitlement from current circulating supply or UTXO balance. Reject negative values, out-of-range totals, overflow, and any crossing of either ceiling. Burns and transaction fees do not replenish the allowance. The reference arithmetic is not a mint or transaction validator.

## HRR-02: evidence
Archive raw evidence with content digests, provenance and immutable ancestry. Verify original serialization, PoW, difficulty, timestamps and every contextual consensus rule by full replay from authenticated history. PoW and timestamps alone cannot establish that blocks predate the revival: post-revival legacy mining can fabricate apparent history. Require an agreed externally corroborated historical-evidence acceptance policy; conflicting candidate histories require a deterministic, publicly specified resolution. Until that exists, fail closed. No remote evidence fetch in consensus validation. Publish accepted evidence commitments and make required data available to independent validators.

## HRR-03: proof of ownership
Wallet signs locally; never upload keys, wallet.dat, passwords or seed phrases. Candidate canonical signing commitment must bind domain/version, original genesis, adopted hash, accepted evidence commitment, historical entitlement identifier(s), recipient script, claim amount and applicable network. Define script-aware authorization for historical output types, including multisig; a generic message signature is not sufficient for every script. Reject unsupported scripts until qualified. Final serialization, signature primitives and malleability rules are pending. A signed claim alone cannot establish historical entitlement.

## HRR-04: reconciliation
Compare authenticated boundary and accepted historical states by transaction/outpoint ancestry, not by a current wallet balance or address delta alone. Track displaced spends, retained originals, historical coinbase entitlements, double claims and competing branches. If an old sender retained or spent boundary coins on Numoneta, later receiver compensation can duplicate economic ownership. Do not automatically compensate either party or confiscate adopted-chain funds. Specify policy and accepted entitlement commitments before enabling any such claim. Record canonical entitlement IDs independent of recipient and claim signature; account for split/merged entitlements. No compensation where unresolved.

## Later batches
Define replay-safe on-chain registry, deterministic reserve exhaustion/allocation policy, approval and dispute resolution without unilateral administrator power, chainstate undo/reorg invariants, wallet/RPC and public verification. Explicitly resolve reserve quantity, historical cutoff/provenance standard, claim allocation under oversubscription, activation and accounting rules. Test malformed evidence, signature replay, recipient substitution, forged legacy mining, double claims, reorgs and supply boundary conditions.

Production issuance is disabled. A full security review, native Numoneta integration, historical replay and Golden Standard qualification are mandatory.
