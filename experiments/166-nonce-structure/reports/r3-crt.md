# Experiment #5 Track R3 — CRT residues (spec frozen before test)

Status: specification written before any R3 code was run.
No local run (CI-only), C only, no Python, no key/WIF output.
"k planted, d derived" is a working hypothesis, not assumed:
candidates are checked as k (`x(kG) mod n == r`, Oracle V2
definition) and separately as d (`dG == Q_published`).

## 1. Modulus justification audit — verdict: none strong

Numbers sourced from the puzzle itself, and whether any of
them independently justifies a CRT modulus family:

| Number | Source | Justifies CRT moduli? |
|---|---|---|
| 2048 = 2^11 | image size; index space; mirror formula | No — a power of 2 is one modulus, not a CRT family; residues mod 2048 are just the indices (dead H1 territory) |
| 256 / 128 / 124 / 64 | tiles / pairs / regular pairs / pairs per arm | No — counts, not moduli; nothing in the post names residues |
| 11 | bits per index; 👆-to-coin distance claim (#119, unconfirmed) | No |
| 18, 23, 44, 47 | exception pair k values | No — not coprime (18,44 share 2), product ~7.8e5, far below n; placement markers, no residue rule stated anywhere |
| 17 | `=` separator length (loose end, Track B) | No — single small number, no rule |
| 2026/06/05 | headline date | No |
| s factors 1861 × 65099 × … | math-review aside, **unverified in CI** | No — unregistered data until re-verified; also s-side, not nonce-side |
| Emoji 17.0 indices themselves | board-internal values | Weak/generic — "modular arithmetic" is a named skill, but no post, hint, or structure names CRT or residues |

**Conclusion: no modulus family is independently justified.**
R3 therefore tests only the small pre-registered exploratory
family below. A residue coincidence is not key evidence.
Only the joint event {reconstruction in range + oracle HIT +
all redundant residues consistent} counts as a finding, and
even then it needs independent re-derivation before any claim.

## 2. What is observable without knowing k

CRT gives three observables that do not require k in advance:

1. **Range:** combining residues in frozen order until the
   combined modulus M first exceeds the group order n yields
   a unique representative x in [0, M). A true encoding must
   have x = k < n. If x ≥ n the variant is dead by range
   (x mod n is *not* a CRT solution and is not substituted).
   Null: x uniform in [0,M), M ∈ (n, n·max m_i], so range
   pass alone has probability n/M = O(1) — not evidence.
2. **Redundant-residue consistency:** the ~80 residues not
   used in reconstruction must satisfy x ≡ a_i (mod m_i).
   This is the predicted pattern, checkable without k.
   Null (residues independent uniform): match probability
   per remaining residue ≈ 1/m_i; expected matches
   Σ 1/m_i ≪ 1 for prime moduli. All-match under null is
   ~Π 1/m_i, astronomically below any correction threshold.
3. **Generalised-CRT consistency** (non-coprime moduli):
   combining all 124 must never hit a gcd inconsistency.
   Null: inconsistencies expected with high probability.

Oracle HIT is the decisive test; 1–3 are the pattern layer.

## 3. Frozen family (36 variants max, 72 oracle checks)

Pairs: within-arm k ↔ 127−k, exceptions skipped, 124 pairs.
Residue source R ∈ {inner idx, outer idx, min, max}.
Modulus source:
- **P:** m_i = i-th prime ascending (2, 3, 5, …), generated
  in code. Canonical-but-generic; not puzzle-sourced.
- **Q:** m_i = the other endpoint's index (inner↔outer,
  min↔max), residue reduced mod m_i. Board-internal.
- **S:** a_i = sequence position i, m_i = inner idx.
  Board-internal (math-review suggestion), inner only.
Order O ∈ {arm-major (A k asc, then B), k-major (k asc, A
then B)}. Pos-189 reading ∈ {pink 145 (unverified), red 144
(independently transcribed)} — both always, delta reported.

Count: R4 × {P,Q} × O2 × pos189-2 = 32, plus S × O2 × 2 = 4.
**Family size F = 36.** Multiple-testing: pattern claims
require p < 0.01/F ≈ 2.8e-4 (Bonferroni). No subset choice:
residues are consumed in frozen order until M > n; the rest
are consistency checks, never selection material.

Procedure per variant (generalised CRT, BIGNUM): combine
x ≡ a_i (mod m_i) iteratively via gcd/lcm until M > n;
record t used; range-check x; oracle-check x as k and as d
only if 0 < x < n; count remaining-residue matches and
expected matches Σ1/m_i; continue combining all 124 and
count gcd inconsistencies. Output: variant label, t,
range pass/fail, matches/remaining, expected, inconsistency
count, HIT/MISS. Candidate scalar never printed.

## 4. Controls (same CI run)

- **Positive/synthetic:** k_test = 0x12345 (public constant),
  residues k_test mod p_i; reconstruction must recover it
  exactly and all remaining residues must match. Validates
  the CRT machinery (sensitivity).
- **Negative C1:** residues deterministically shuffled
  (LCG seed 1), same prime moduli — expect range/oracle
  miss and matches ≈ expected ≪ remaining.
- **Negative C2:** first residue perturbed by +1 — expect
  consistency collapse vs any true encoding.
- Candidate-1 style harness check is inherited from Oracle
  V2 selftest (separate gate, already green).

## 5. Stopping / interpretation rules

- All 36 miss or die by range/inconsistency → this CRT
  family is dead; CRT in general is not refuted, but no
  new modulus family may be invented from the residuals
  (that would be post-hoc; it needs new source evidence,
  e.g. from R4 source audit).
- Matches ≫ expected without oracle HIT → pattern only,
  reported with Bonferroni-corrected p; not key evidence.
- Oracle HIT + full consistency → candidate discovery;
  verification is a separate stage (independent
  re-derivation from image, dG = Q confirmation, owner
  report; scalar never in repo/log).

## 6. Code

`experiments/166-nonce-structure/r3.c` — args
`transcription.csv 17.0=<emoji-test path>` (seat-162
convention), link `-lcrypto -lm`. Parser carries the
bounds-checked `copy_group` fix; compile under
`-Wall -Werror=format-truncation`.
