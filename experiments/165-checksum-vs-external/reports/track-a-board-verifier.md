# Experiment #4 Track A — Board as verifier vs board as carrier

Status: SPECIFICATION written before any Track A test (2026-12-29).
Instrument: `../tracka.c` (C only, measurements only, no candidate
generation, no scalar/key/WIF output). Verdict pending CI run by
parent. Dead families (direct index, permutation/rank,
orientation/mixed, simple PRNG/LCG, signature-bridge relations)
are NOT rerun here.

## 1. The question, stated identifiably

Three models compete:

- **M1 Carrier.** The 124 free symbols (one per regular pair; the
  partner is determined by `idx(partner) = 2047 − bitrev11(idx)`)
  encode the secret/nonce in some projection not yet found.
  Experiment #3 killed the direct/permutation/orientation/simple-
  generator projections, not M1 itself.
- **M2 Verifier.** The board is derived from an external secret or
  candidate by a deterministic function F, i.e. board = F(secret),
  and its role is to let a solver *check* a candidate obtained
  elsewhere in the first post. Mirror relation = integrity
  constraint, exceptions = validation markers, Unicode identity =
  checksum input.
- **M3 Self-consistent layer.** The board was constructed to
  satisfy the mirror constraint with sampled filler; it proves
  transcription + Emoji 17.0 list identity ("the obvious weird
  thing") but carries no secret and verifies nothing external.
  Secret lives entirely elsewhere in the first post.

**Identifiability limit (the central honest point).** A checksum
is only a checksum relative to a specified F. Without a candidate
F, M2 is unfalsifiable from board-internal data alone: any board
is "F(secret)" for some F. Likewise, if F is a good mixing
function, M2's board is statistically indistinguishable from
M3's sampled filler and from M1 with a whitened projection.
Therefore Track A cannot "prove checksum" from the board alone.
What it *can* do:

1. Test whether the free symbols deviate from uniform sampling
   without replacement in ways a *simple* F (algebraic, no
   hashing per author constraint) or a *simple* carrier
   projection would produce — structure would favour M1/M2-simple
   over M3; no structure favours M3 or M2-whitened, and pushes
   the search to Track B (first-post audit) for F or the secret.
2. Quantify the board's integrity-check strength as actually
   demonstrated (it already functioned as one: see §3).
3. Assess exception markers as validation legend vs data.

## 2. Pre-registered tests (finite family, thresholds fixed now)

Canonical free sequence: arm A k=0..63 inner tiles, then arm B
k=0..63 inner tiles skipping the 4 exception pairs → 124 free
indices; orbit id = rank of min(idx, partner(idx)) among the 1024
orbit minima (uniform on 0..1023 under the null). Both pos-189 readings
(pink idx 145 corrected / red idx 144 original) are measured;
pos 189 remains UNVERIFIED (grey favours red).

- **T1 Orbit selection uniformity.** Bit frequencies of the 124
  orbit ids (10 bits), residue chi² mod m for m = 2..16, sorted
  orbit-id gap mean/variance/max. Null: uniform sample of 124
  distinct orbits from 1024. Signal threshold: any chi² exceeding
  the 0.1% point for its df after Bonferroni over the 25
  statistics in T1, or gap variance outside the analytic
  without-replacement range by >4σ. (Seat 162 already showed
  distinctness itself is deliberate: P(no collision)≈4.2e-4 under
  independent sampling — sampling *without replacement* is the
  null here, not a finding.)
- **T2 Orientation balance.** Orientation bit (idx > partner) and
  bit10 counts per arm and total; runs count in canonical order.
  Null: Binomial(124, ½) / runs distribution. Signal: |z| > 3.5
  on any of the 5 statistics.
- **T3 Unicode-identity composition.** Group composition of the
  124 free tiles vs the fq[0..2047] pool base rates (chi²), and
  codepoint-length distribution of free tiles vs pool (chi²).
  Null: author sampled indices uniformly from the pool. Signal:
  chi² beyond 0.1% point. A deviation would mean glyph identity
  (not just index) was selected — consistent with checksum-over-
  identity or thematic construction; no deviation means identity
  is a passive label for the index.
- **T4 Global checksum-shaped invariants.** XOR and sum (mod 2048)
  of free indices, total and per arm; XOR/sum of orbit ids.
  Pre-registered "round" target set: {0, 1, 2046, 2047} for XORs,
  {0, 1, 1024, 2047} for sums mod 2048. 8 statistics × 4 targets
  / 2048 ≈ 1.6% false-positive budget, stated now. A hit is a
  *lead*, not proof: it must then predict something external
  (Track B) before it counts.
- **T5 Adjacent-pair relations.** Count of consecutive canonical
  free-index differences ≡ 0 mod m, m ∈ {8, 16, 32}, vs shuffled
  negative control (1000 deterministic shuffles in-instrument).
  Signal: empirical p < 0.001 on any m (Bonferroni ×3).
- **T6 Exception-marker determinism.** For each exception pair at
  arm-B k ∈ {18,23,44,47}: does k equal (orbit(k−1) ± orbit(k+1))
  mod 64, or (orbit(k−1) XOR orbit(k+1)) mod 64, using neighbouring
  regular arm-B pairs? 4 pairs × 3 formulas = 12 checks, chance
  ≈ 12/64 ≈ 19% for ≥1 hit — a single hit means nothing; signal
  requires ≥3 of 4 pairs under one formula (p ≈ 4·(1/64)³ ≈ 1.5e-5).
  This tests "markers placed by board content" vs "markers placed
  by author legend".

Negative controls: T5 shuffles; T1–T3 analytic nulls; T4/T6
explicit false-positive budgets. Multiple-comparison total across
Track A ≈ 50 statistics; nothing below p≈1e-3 (corrected) will be
called signal, and no post-hoc statistic will be added after CI.

## 3. What is already established (prior seats, not retested)

- Mirror constraint strength: each regular pair carries an 11-bit
  constraint; a random board satisfies all 124 with probability
  ≈ 2^-1364. As an integrity check it detects any single-tile
  transcription error unless the error lands exactly on the
  predicted partner (prob. 2^-11 per pair). It has *already
  functioned* as an error-correcting checksum in practice: the
  ninja tone (pos 251) correction was independently confirmed,
  and pos 189 is precisely a checksum-vs-eyeball conflict
  (formula says pink 145, grey says red 144). This is evidence
  the constraint is real and load-bearing, but it is equally
  predicted by M1, M2, M3 — it does not discriminate.
- Exceptions: all 8 objects arm B, exactly 4 complete pairs
  (p≈2.6e-8 random), thematic legend (❓🔑⚠️🧩💡🪙🔓🧮), no
  shared index transformation, identity entropy ≈0 if thematic.
  Deliberate markers, almost certainly not data. A legend fits
  M2 (validation markers: "question, key, warning, puzzle, idea,
  coin, unlock, abacus") and M3 (thematic decoration) equally;
  it fits M1 only as overhead.
- Capacity 1352.8 bits vs 256 needed; redundancy ratio ≈5.3×.
  Under M1, ~1100 bits are filler/decoy. Under M2, the whole
  board is checksum output and redundancy is the point. Under
  M3, redundancy is construction artefact. Capacity alone does
  not discriminate; Experiment #3's failure of every simple
  projection weakly shifts prior from M1-simple toward M2/M3.
- Version cliff (16.0→0, 17.0→124, 18.0→0): board pins the exact
  Unicode list. Under M2 this is checksum-input pinning; under
  M1 it is decoder pinning; under M3 it is the puzzle layer
  itself. Non-discriminating, but any F proposed by Track B/C
  must be Emoji-17.0-aware or explain why not.

## 4. Falsifiable predictions by model

- **M1 (carrier, non-simple projection):** predicts some subset/
  projection structure exists; T1–T5 may show weak deviations if
  the projection is algebraic. Falsified only projection-by-
  projection (Exp #3 did four families). Track A nulls do NOT
  falsify M1.
- **M2-simple (algebraic F, no hashing):** predicts board-internal
  algebraic invariants (T4/T6 hits) or composition bias (T3),
  because simple F cannot whiten. Clean nulls on T3/T4/T6
  falsify M2-simple and leave only M2-whitened (which contradicts
  "no hashing" unless F is the curve arithmetic itself — e.g.
  board derived from k·G coordinates, a Track B/C question).
- **M2-whitened / M3:** predict clean nulls everywhere in T1–T6.
  Indistinguishable from each other by Track A; discriminated
  only by Track B finding (or failing to find) an external
  secret/F in the first post. If Track B finds a candidate
  derivation, M2 makes a sharp prediction: F(candidate) must
  reproduce all 124 free symbols (or a stated subset) exactly —
  one mismatch kills that F. That is the decisive experiment,
  and it belongs to the combined-artifact team, with Track A's
  instrument as the checker.
- **Pos 189:** if red is confirmed, M1-brittle (derivation
  sensitive to that tile) is damaged and author-error /
  checksum-tolerant readings gain; if pink, the board's checksum
  corrected human transcription twice, strengthening "constraint
  is designed" under all models.

## 5. Verdict criteria (fixed before CI)

- Any T1–T6 signal at corrected p<1e-3 → structure exists;
  escalate that statistic to a named hypothesis with an external
  prediction before believing it.
- All null → board-internal data is consistent with uniform
  without-replacement sampling; M2-simple falsified; M1-simple
  further weakened; priority shifts to Track B external secret/F
  hunt and M2-whitened-via-curve / M3 discrimination there.
- Either way, "board is a checksum" will NOT be claimed from
  Track A alone. Only an F that reproduces the board from an
  external candidate (or a carrier projection that oracle-HITs)
  settles M1 vs M2 vs M3.
