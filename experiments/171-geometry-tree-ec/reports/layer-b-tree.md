# Experiment #8 Layer B — 11-bit tree / reverse-complement involution

Status: specification + instrument written, **not run locally**
(CI-only per workspace law). No candidate generation, no
key/WIF/scalar. Canonical board 123/124, pos189 red, Emoji 17.0
pinned. Instrument: `../layerb.c`
(args `transcription.csv 17.0=<emoji-test.txt>`).

## 1. Pivot 129 — definitional, not independent structure

**Verdict first: the 129 pivot is a definitional consequence of
within-arm pairing. It is not new evidence.**

Proof. Each arm has 128 tiles; arm-order positions are 1..128.
Within-arm pairing (seat 161, proven) pairs arm-order `o` with
`129 − o` — for **every** pair, regular or exception, by
construction. Hence:

- B-arm exception pairs in arm order: (19,110), (24,105),
  (45,84), (48,81) — each sums to 129 automatically.
- Draw positions are 2× arm order on arm B, so draw sums are
  258 automatically: 38+220, 48+210, 90+168, 96+162.
- Sorted exception draw positions 38,48,90,96,162,168,210,220
  are symmetric about 129 because each element's pair is
  `258 − x`; a symmetric sorted list has palindromic gaps
  (10,42,6,66,6,42,10) automatically.
- Arm A pairs likewise sum to 256 in draw positions
  (e.g. the failing pair 67+189=256). Nobody would cite that
  as a second reflection; the B-arm 258 is the same fact.

What *is* independent evidence (seat 162) is that the 8
exception glyphs form 4 complete within-arm pairs, all on
arm B (p≈2.6×10⁻⁸ under random placement). The pivot/gap
palindrome adds **zero** information beyond that. Clue-mortality:
"129 pivot as separate structure" is **dead on arrival** —
retired by definitional proof, no CI run needed for this part.
`layerb.c` still prints pair sums/gaps so CI confirms the
arithmetic on the canonical board.

### Does 129 mark a tree node / missing leaf / branch boundary?

- As an **arm-order** quantity, 129/2 = 64.5 is the arm midpoint
  (between inner half 1..64 and outer half 65..128) — again
  definitional, true for any 128-tile arm.
- As an **11-bit leaf index**, 129 = `00010000001`. Branch
  boundaries in a binary tree are at multiples of powers of
  two (128, 256, …); 129 is the second leaf of the second
  128-block, not a node boundary, not a missing-leaf marker
  by position. Its T-partner is T(129)=1015. Whether leaves
  129/1015 are occupied on the board is printed by the
  instrument (`leaf129`) — occupancy either way is a single
  tile fact, not a boundary property, and no prediction was
  registered for it. It must not be retro-fitted into one.

## 2. T as tree automorphism — what is already forced

T(i) = 2047 − bitrev11(i); in bits,
T(b₁₀…b₀) = b̄₀…b̄₁₀ (reverse-complement). Forced facts, not
discoveries: T(T(i))=i; popcount(i)+popcount(T(i))=11; no fixed
points (middle bit would need b₅=b̄₅); 1024 orbits of size 2.
On the tree this is leaf reversal composed with complement —
an automorphism of the 11-level binary tree that maps level
structure onto itself reversed. FFT bit-reversal / hypercube
language is a valid *description*; it is not evidence the
author used FFT/tree machinery. The board occupying 124 whole
orbits (123 matched + 1 off-by-one) is the proven content.

**Level counts are not independent evidence.** For a matched
pair, partner's bit_b = NOT(bit_{10−b}) of the first tile.
So per-level one-counts obey ones_b + ones_{10−b} ≈ #pairs
(up to the 67/189 defect and exceptions). Any "level
distribution anomaly" that merely restates this is circular.
The instrument prints, per bit level 10..0, among the 248
regular tiles: ones (expected 124 under random distinct
indices), arm A/B split, inner/outer arm-order split (spatial
proxy only — true polar coordinates are Layer A), tone vs
no-tone ones, and per-CLDR-group [ones,total]. These are
descriptive coordinates for cross-layer comparison, with the
T-constraint stated in the output so nobody re-discovers it.

## 3. Walsh–Hadamard representation test (pre-registered)

Question: does board occupancy of the 2048 leaves carry
binary-tree (Walsh) structure **beyond** the proven mirror
relation? A naive null (random 248 leaves) is invalid: T-pair
occupancy alone creates Walsh correlations, so beating it
would only re-prove the mirror.

Frozen design (in `layerb.c`):
- Occupancy indicator over 2048 leaves (248 regular tiles;
  exceptions ≥2048 excluded — they are not leaves of this tree).
- Statistic: max |W[mask]| over mask≠0, W = Walsh–Hadamard
  transform of occupancy.
- Null: 500 trials, each 124 uniformly random T-orbits with
  **both** leaves occupied (248 leaves, mirror preserved),
  deterministic LCG seed fixed in source.
- **Falsification criterion:** if ≥1/500 control trials reach
  the observed max, verdict NO_EXCESS — tree branch claims no
  structure beyond mirror. EXCESS_BEYOND_MIRROR requires
  observed > all 500 controls, and even then it is a
  representation signal needing a named mechanism, **not**
  key recovery and not a nonce candidate.

## 4. Falsification criteria (frozen before CI)

1. Pivot 129: already falsified as independent structure by
   the definitional proof in §1. No result revives it without
   a quantity that is *not* implied by within-arm pairing.
2. Tree branch: NO_EXCESS in §3 closes "extra Walsh/tree
   structure beyond mirror" for this statistic. Per-level
   counts alone can never reopen it (T-constraint, §2).
3. 129 as node/boundary: closed in §1 (not a boundary;
   occupancy is unregistered single-tile data).
4. Crypto connection: nothing in Layer B produces a scalar
   or point; any EC claim must come from Layer C with a
   named operand, per Experiment #8 criteria.

## 5. What Layer B can legitimately hand to Layers A/C

- Coordinate system: leaf = 11-bit index, orbit = pair,
  level = bit position; arm/inner-outer/tone/group counts per
  level as a shared table.
- One binary question with a frozen answer rule: Walsh excess
  beyond mirror, yes/no.
- A retired clue (129 pivot) so A/C do not spend on it.

Expected outcome honestly stated: the mirror relation is
already a complete description of the index layer; the most
likely CI result is NO_EXCESS, which would mean the tree
language redescribes the board without adding structure —
useful to know, and exactly what the falsification rule is for.
