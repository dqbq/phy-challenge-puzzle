# Seat 161 — Mirror formula reproduction (huanca2 #136)

Status: **REPRODUCED 124/124** — CI run 52455071666 GREEN (7s selective),
commit 267f948, branch experiment-161-mirror. Machine-readable output:
`result.json` (extracted from that CI log).

## The pinned configuration

- Emoji list: Unicode **Emoji 17.0** `emoji-test.txt`
  (sha256 `1d8a944f88d7952f7ef7c5167fef3c67995bcae24543949710231b03a201acda`),
  fully-qualified entries in CLDR order, 0-based index.
  (fq_all, fq_smileys_people and rgi lists give identical indices for
  these tiles; all three measured 124/124.)
- Normalization: strip FE0F before lookup.
- Pairing: **within-arm** — arm position k pairs with 127−k in the
  same arm (64 pairs per arm, 128 total).
- Formula: `idx(partner) = 2047 − bitrev11(idx(tile))`.
- Transcription: seat 114 revised variant with two corrections
  (below). Eligible pairs exactly 124; the 4 object pairs are
  ineligible (object indices ≥ 2048) and are the exceptions.

## How it was found (no hardcoded pass)

20,160 candidates measured in C: 7 Unicode versions (13.1–18.0,
hashes in CI log) × 10 lists × 4 normalizations × 4 pairings ×
base 0/1 × 3 formulas × 3 transcriptions. Progression:

- seat002 transcription: 118/121 eligible.
- seat114 revised variant: **122/124**.
- Mismatch report named the 2 failing pairs; both were our
  transcription errors, and the formula predicted the corrections:
  - positions 5/251: ninja at 251 keeps **medium-light tone**
    (seat002 was right; seat114's revision to default broke it).
  - positions 67/189: tile 189 is **pink heart** (U+1FA77),
    not red heart — predicted idx 145 vs red heart 144.
- Corrected transcription: **124/124, mismatches []**.

## Exceptional pairs (all arm B, within-arm)

| k | positions | glyphs |
|---|-----------|--------|
| 18 | 38 / 220 | ❓ red question mark / 🧮 abacus |
| 23 | 48 / 210 | 🔑 key / 🔓 unlocked |
| 44 | 90 / 168 | ⚠️ warning / 🪙 coin |
| 47 | 96 / 162 | 🧩 puzzle piece / 💡 light bulb |

## What this establishes

- Transcription is now locked by an algebraic consistency check:
  any single-tile misread breaks its pair (as ninja/pink-heart did).
- Free data = 124 symbols (one per regular pair) + 4 exception
  pairs. The 256-independent-symbols abstraction was wrong.
- Unicode version is pinned by measurement: 17.0 only (other
  versions measured far below; see result.json top10).
- Lean side (`lean/Oracle.lean`, CI GREEN run 52454820449):
  partner map is an involution on 0..2047, pair counting,
  nonce-determines-key algebra.

## Infrastructure (user orders 2026-12-29)

- No Python: seat in C (`run.c`), oracle in C (`tools/oracle.c`,
  OpenSSL EC, selftest GREEN run 52454455271), proofs in Lean.
- Selective CI: only changed experiment/oracle/Lean runs; no
  extra reruns. Full-run CI 52453406443 was cancelled on order.
- ANALYSIS.md, seat 149 registry, Batch 16 architecture untouched.
- No scalar/key/WIF anywhere in this seat.

## Next gate (not launched)

Exception analysis + information theory (124 free symbols vs nonce),
per user's Evidence-First Pipeline. Awaiting user go-ahead.

Verdict tightened to best==124 (verification audit, seat 162).
