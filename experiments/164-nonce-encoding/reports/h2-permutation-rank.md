# Experiment #3 H2/H3 — Permutation + Rank encoding

Status: SPEC WRITTEN BEFORE TEST (2026-12-29), implementation
`../h2.c`, NOT run locally (CI-only law). No result claimed here.

## Definitions (fixed before any test)

- Pairs in canonical order: arm A k=0..63, then arm B k=0..63,
  skipping the 4 exception pairs (arm B k=18,23,44,47) → 124 pairs.
- Per pair: `a` = Emoji-17.0 fq index of k-side tile,
  `b = partner(a) = 2047 - bitrev11(a)` (verified 124/124 seat 161;
  honest core 122/124, pos 189 pink/red unverified).
- Three representatives per pair, all distinct across the 124:
  R1 `a`, R2 orbit-id `min(a,b)`, R3 `max(a,b)`.
- `rank[i]` = rank of representative i among the sorted 124 (0..123).
- `lehmer[i]` = #{j>i : rank[j] < rank[i]} (factorial number system).
- `invpos[v]` = position i where rank[i]=v (inverse permutation).
- `rankdiff[i]` = (rank[i+1]-rank[i]) mod 124, i=0..122.
- Two transcription variants run through the identical family:
  pink heart pos 189 (seat-161 corrected) and red heart pos 189
  (both original transcriptions), because pos 189 is unverified.

## Finite enumerated family (no post-hoc rules)

Per representative (3) × sequence (rank, lehmer, invpos, rankdiff):
- byte windows at offsets {0,31,62,92} (rankdiff {0,30,61,91}),
  forward and reversed: 8
- 7-bit packed stream (MSB-first and LSB-first), first 32 bytes and
  last 32 bytes: 4; reversed sequence MSB-packed first/last: 2
→ 14 per sequence, 56 per representative, 168 total.

Factorial/mixed-radix big integer (Horner):
reps (3) × digit sequence (lehmer forward, lehmer reversed,
rank-as-digits) × reduction (mod curve order n, low 256 bits,
high 256 bits) → 27.

Inversion scalars: reps (3) × {inversions, C(124,2)-inversions} → 6.
(Parity alone is 1 bit and cannot be a scalar; reported as statistic
only, not a candidate — 1-bit models already dead, seat 162.)

Total per transcription variant: 168+27+6 = **201 candidates**;
× 2 variants = **402 candidates**, each oracle-checked as k
(x(kG)=r) and as d (dG=target) → **804 oracle checks**, deduped
by exact 32-byte value before checking (unique count printed).
No hashing (author: no hashing), no arbitrary parameters, no
exception-pair bits, no Klein-4, no s/H relation assumed.

## Implementation

`h2.c`: parses transcription.csv + Emoji 17.0 emoji-test.txt
(same corrected-transcription handling as seat 162, plus red-heart
variant switch), builds pairs/representatives/ranks, generates the
family above, checks via minimal OpenSSL EC code copied from
`tools/oracle.c`. Output: JSON counts + HIT/MISS per family only;
candidate scalars are never printed. Exit 0 unless HIT (then
prints HIT + family label only, still no scalar).

CI integration needed (parent): compile with `-lcrypto -lm`,
args transcription.csv + 17.0=emoji-test path like seat 162.

## Interpretation limits

- A MISS refutes only this enumerated family, not permutation/rank
  encoding in general (e.g. rank among all 1024 orbits, interleaved
  arms, exception-slot-aware ordering are different families).
- Rank among sorted 124 discards orbit identity gaps; if author
  encoded orbit ids directly that is H1, not H3.
- Lehmer value of 124! ≈ 2^671; mod-n/low/high reductions are
  guesses about truncation, labelled as such.
