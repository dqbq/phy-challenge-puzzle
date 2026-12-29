# Seat 164 — Experiment #3: nonce encoding discovery

Status: tracks complete, CI verification this commit.
Spec-first families, C+Lean only, oracle HIT/MISS only,
no scalar/key/WIF output. Payout order on solve recorded
by owner (2026-12-29) in memory, not in repo.

Tracks (reports/): H1 direct index (2112 candidates),
H2/H3 permutation+rank (402), H4/H5 orientation+mixed (198),
redundancy/seed (pattern tests, no candidates),
crypto verification harness + Lean algebra, adversarial.

Redundancy verdict (pre-CI, awk-measured): simple modular/
linear generation dead — AP/LCG at construction floor,
Berlekamp-Massey 682/1364 (random), GF(2) rank 11/11.
Excess capacity = sampled filler; look for subset/projection
carrying 256 bits, not whole-sequence generator.

Adversarial: only oracle HIT is evidence; checksum-board
alternative serious; pos189 red would imply derivation is
not brittle to that tile.

CI fix round: NonceVerify omega->ring calc.

CI verdict: GREEN run 52457029040. Hits 0 everywhere:
H1 622 unique / 1244 checks, H2/H3 201 / 402, H4/H5 198 / 396,
redundancy NO_SIMPLE_GENERATOR_SIGNAL (BM 682/1364, rank 11),
verify selftest OK 2844 candidates/s, Lean NonceVerify OK.
Enumerated families dead; encoding still unknown. Next:
subset/projection or checksum-board competing track.
