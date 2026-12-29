# Seat 164 — Cryptographic verification harness (Experiment #3 track)

Files: `verify.c` (C, OpenSSL EC), `NonceVerify.lean` (core Lean).
Written 2026-12-29, not run locally (CI-only law); parent integrates
into selective CI. No Python. No candidate scalar is ever printed.

## Design

Input: hex candidate lines on stdin, optionally `label<TAB>hex`
(label restricted to `[A-Za-z0-9_-]{1,64}`, otherwise dropped —
a label can never smuggle a scalar into the log). Blank/`#` lines
skipped; malformed or out-of-range (`0`, `≥ n`) lines counted as
invalid, never echoed.

Per candidate, **one** scalar multiplication P = x·G serves both
roles:

- **as k:** x(P) == r (`4775bc7c…06b2f8`)
- **as d:** compress(P) == target pubkey (`02425afd…6650eb`)

Output: `HIT k|d line=<n> label=<label>` lines only, plus
`SUMMARY tested= invalid= hits= seconds= candidates_per_sec=`.
Exit 0 iff at least one hit. `selftest` mode: 2G known-answer,
check(1) misses both roles, check(0) invalid, then bench.
`bench <n>`: synthetic throughput.

## Why check-k is decisive

- It needs **no message layout**: x(k·G) = r is a pure curve
  statement. Even if seat 116's z were wrong, a check-k hit
  cannot be an artifact of z.
- Given exact z (seat 116) and r ≠ 0, d = (s·k − z)·r⁻¹ mod n is
  then forced and unique — proved in `NonceVerify.lean`
  (`signature_equation_of_check_k`, `key_unique_of_check_k`,
  `derivation_recovers_key`). A hit therefore ends the puzzle:
  derive d, confirm compress(d·G) = target with the same harness
  (feed derived d back as a candidate; expect `HIT d`), and only
  then report HIT to the owner in chat — never the scalar.
- Checking both roles from one multiplication also covers
  encodings that produce d directly, at zero extra cost.

## False-positive rate

- check-d: exactly one scalar in [1, n) hits → P ≈ 1/n ≈ 2^-256
  per random candidate.
- check-k: k and n−k give the same x-coordinate → exactly two
  preimages → P ≈ 2/n ≈ 2^-255 per random candidate. The sign
  symmetry is stated in Lean (`neg_nonce_equation`); the curve
  identity x(−P) = x(P) is standard.
- At any feasible stream size (even 10^12 candidates), expected
  false hits ≈ 10^12 · 2^-255 ≈ 10^-65. A HIT is a solution,
  not a statistical event. Conversely, MISS over a structured
  family is a clean negative for that family — no threshold or
  near-miss interpretation exists, by design.

## Throughput

One OpenSSL generator multiplication per candidate (both roles).
`bench` measures it in CI; the seat-161-era oracle selftest is the
reference point. If a track needs >10^7 candidates, that is a
design smell for this puzzle (author: smart approach <5 ms) —
the harness is for verifying structured candidates from the
encoding tracks, not brute force.

## Integration notes for parent

- CI selective: compile+selftest only when `verify.c` changes;
  run stream mode only with a candidate file produced by an
  encoding track in the same job (candidates never committed).
- Lean: add `NonceVerify.lean` to the Lean step condition like
  seat 162's `Verify.lean`.
- Acceptance for any claimed encoding: its candidate stream,
  regenerated from the image by an independent implementation,
  produces `HIT k` (or `HIT d`) here with no manual correction.
