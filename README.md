# Numoneta Historical Restitution (HRR)

Numoneta-only Profundus module. Experimental engineering; no production claim approval or issuance is implemented or authorised.

The adopted revival boundary is block 175168 of the original AMLToken precursor ledger. This is an explicit revival boundary, not proof that no later historical blocks existed. Subsequent evidence must never automatically replace the adopted ledger.

The agreed ultimate ceiling is 500,000,000 NUMT (300,000,000 above the historical ceiling). A separately fixed restitution allowance lies **inside** this cap. Unclaimed allowance is never minted, transferred to mining or treasury, replenished, or held in a reserve wallet. No amount of reserve has yet been approved.

See [protocol foundation](docs/PROTOCOL.md). The C++17 reference library checks chain identity and integer accounting bounds only. It deliberately cannot validate claims, authenticate historical blocks, verify ownership, or create coins. Do not use it as a consensus implementation.

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

MIT; see LICENSE. Numoneta is the sole intended integration.
