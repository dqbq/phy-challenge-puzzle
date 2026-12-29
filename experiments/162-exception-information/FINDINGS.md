# Seat 162 — Experiment #2: exception & information analysis

Status: CI GREEN run 52455941899 (24s selective, seat162 C + Lean Verify),
commit. Six role reports in `reports/` (geometry, unicode-exception,
information, signature, verification, adversarial). Core measurement
`run.c` (C), independent second implementation `Verify.lean` (Lean,
structural-recursion bit reversal, independently extracted indices).

## Honest core (adversarial correction)

Independent evidence is **122/124**, not 124/124: ninja tone
(pos 251) is independently supported (seat002 reading), but
**pink heart (pos 189) has zero independent support** — both
transcriptions read red heart; it was relabelled from the formula
prediction. 122/124 is already decisive (chance ≈ 10^-404;
Bonferroni over 20,160 candidates negligible), but pos 189 must
not be cited as transcription truth until blind/grey-level
re-transcription verifies it. Version sensitivity is a cliff:
16.0 → 0/119, 17.0 → 124/124, 18.0 → 0/122.

## Exception pairs (Emoji 17.0 fq index, all arm B)

| k | positions | pair | idx | idx−2048 |
|---|-----------|------|-----|----------|
| 18 | 38/220 | ❓ 2753 / 🧮 1F9EE | 3559/3281 | 1511/1233 |
| 23 | 48/210 | 🔑 1F511 / 🔓 1F513 | 3373/3370 | 1325/1322 |
| 44 | 90/168 | ⚠️ 26A0 FE0F / 🪙 1FA99 | 3463/3315 | 1415/1267 |
| 47 | 96/162 | 🧩 1F9E9 / 💡 1F4A1 | 3164/3294 | 1116/1246 |

- No shared transformation: exhaustive offset −64..+2048 × 11/12-bit
  × plain/complement × both directions = 0 hits for all 4 pairs;
  ⚠️/💡 alone 0 hits (huanca2's specific claim confirmed).
- Regular tiles: all 248 idx < 2048 (max 2044), **all distinct**;
  no board tile in [2045, 3163]. Exceptions are a disjoint
  population (Objects 5, Symbols 2, Activities 1), not boundary
  clipping. 🔑/🔓 Δ=3 is CLDR semantic grouping.
- Geometry is index-space, not image-space: partners neither
  antipodal nor equal-radius (ratios 1.30–2.43); exception angles
  ordinary except k=18 near-antipodal. All 8 objects in arm B
  (p≈0.0035 random) and exactly 4 complete within-arm pairs
  (p≈2.6e-8 random) — deliberate placement. k={18,23,44,47}:
  no Klein-4 closure, gaps 5/21/3.
- Absolute pixel coordinates unavailable (seat 016 fit constants
  never committed); geometry numbers are phyllotaxis-model-relative.

## Information (capacity, not content)

- partner map: 0 fixed points, **1024 orbits**; per regular pair
  10 bits orbit + 1 bit orientation = **11 bits capacity**.
- 124 pairs: 1364 bits independent capacity; distinct-orbit
  (observed: all 124 orbits distinct, P≈4.2e-4 if independent —
  author sampled without replacement) → 1352.8 bits.
- Exceptions: position C(64,4)=19.28 bits (arm B by design);
  identity ≤87.1 bits random-from-pool, ≈0 if thematic markers
  (most plausible); orientation ≤4. Total 27–114 bits.
- Vs 256-bit scalar: need 2.065 bits/pair average; capacity ~5×
  headroom — most capacity must be redundancy/decoy/seed expansion.
  **1-bit-per-pair readings are information-theoretically dead**
  (124 + max 114.4 = 238.4 < 256). s's 71 bits are public
  constraint, not secret entropy.
- Capacity ≠ content: 124/124 proves consistency, not that 256
  bits of nonce are encoded. No encoding claim made here.

## Signature bridge: clean negative

No exact relation between s bytes / H point bytes and exception
indices, k values, positions, or free-index statistics; all
coincidences at chance level with estimates in reports/signature.md.
Dead families (sel9, k-stream, H-y) not rerun. No nonce candidates
generated, per user order.

## Verification

- Independent awk extraction: fq total 3944, spot indices match,
  exception indices ≥2048. Lean Verify.lean: involution/range over
  2048, both corrected pairs, red-heart counterfactual fails.
- run.c audit: no hardcoded pass; verdict tightened to best==124.
- No Python anywhere; selective CI only; main/ANALYSIS.md/registry
  untouched; no private key/WIF in any output.

## Open / next gate

1. Blind re-transcription of pos 189 (pink vs red heart) — the one
   unverified tile.
2. Missing structure: where in the 1352-bit capacity the ~256-bit
   nonce lives (seed expansion? subset of pairs? exception-led?).
   Awaiting user direction before nonce-derivation hypotheses.

CI verification run: seat161+162 C + Lean Verify together.
