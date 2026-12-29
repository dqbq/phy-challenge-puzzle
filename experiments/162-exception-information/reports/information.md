# Experiment #2 — Information-theoretic analysis

Seat 161 established (CI 52455071666): 124 regular mirror pairs obey
`idx(partner) = 2047 − bitrev11(idx(tile))`, Emoji 17.0 fully-qualified
CLDR order, 0-based, FE0F stripped, within-arm pairing k ↔ 127−k.
4 exception pairs (arm B, object glyphs, indices ≥ 2048).

This report counts **capacity** (how many distinct boards the structure
admits) under explicitly separated assumptions, and separates it from
**actual entropy** (how much independent information this board carries),
which capacity alone cannot prove. User warning honoured throughout:
124 symbols ≠ 124 bits — in fact the count goes the other way.

Independent check: an awk re-derivation from the pinned emoji-test 17.0
(sha256 `1d8a944f…acda`, matches seat 161) and the corrected
transcription reproduced eligible 124, match 124, exception indices
3559/3281, 3373/3370, 3463/3315, 3164/3294. No Python used.

## 1. Orbit structure of the partner map

`partner(x) = 2047 − bitrev11(x)` on {0,…,2047}. In bits:
partner bit i = NOT(bit 10−i of x).

- **Fixed points: 0.** A fixed point needs bit 5 = NOT(bit 5).
- Involution (Lean-proved, `lean/Oracle.lean`) with no fixed points
  ⇒ **1024 orbits of size 2**.
- A regular pair slot has two distinguishable ends (arm position k
  and 127−k). Choosing the tile at one end (2048 options) determines
  the other. Equivalently: choose an orbit (1024 ways, 10 bits) and
  an orientation (2 ways, 1 bit).

**Per regular pair: exactly 11 bits of capacity** if the index is
uniform over 0..2047; 10 bits if orientation is not a free choice
(e.g. fixed by arm/position convention). Note the pool restriction
this implies: regular tiles come only from the first 2048
fully-qualified entries (Smileys 171 + first 1877 of People & Body).

## 2. Regular pairs: total capacity

| Assumption | Count | Bits |
|---|---|---|
| 124 independent pairs, orientation free | 2048^124 | **1364.00** |
| 124 independent orbits, orientation fixed | 1024^124 | **1240.00** |
| Distinct orbits, assigned to ordered slots, orientation free | P(1024,124)·2^124 | **1352.80** |
| Distinct orbits, unordered set only | C(1024,124) | **540.57** |

Empirical fact bearing on which assumption the author used: the 124
observed orbits are **all distinct** (124 distinct, 0 repeats). Under
independent uniform choice with replacement, P(no collision) =
∏(1024−i)/1024 ≈ **4.2×10⁻⁴** (≈7.5 collisions expected). So the
author almost certainly sampled orbits **without replacement**
(permutation-like generation), or the encoding itself guarantees
distinctness. This removes only ~11.2 bits vs the independent model.

Bit frequencies of the 124 first-end indices (bit0…bit10 ones-count):
70 75 73 56 62 60 67 61 71 64 57 (expected 62 ± 5.6 each;
χ² ≈ 17.1 on ~11 df — unremarkable). No bit is obviously pinned or
biased at this sample size; consistent with, but not proof of,
near-uniform index choice.

## 3. Exception pairs: capacity under separated assumptions

Identity (8 glyphs, indices 3164–3559 observed):

| Pool assumption | Ordered assignment | Unordered set |
|---|---|---|
| Any fq entry ≥ 2048 (pool 3944−2048 = 1896) | log2 P(1896,8) = **87.09** | 71.79 |
| Objects+Symbols groups (266+224 = 490) | log2 P(490,8) = **71.41** | 56.11 |
| Thematic hand-picked markers (❓🔑⚠️🧩💡🪙🔓🧮) | **≈ 0** as a data channel | ≈ 0 |

The third row matters: these glyphs read as semantic markers
(question, key, warning, puzzle, idea, coin, unlock, abacus), so
treating their identity as ~87 random bits is almost certainly an
overcount. Their information, if any, is more plausibly in
**position and pairing**.

Position: choose which 4 of the 128 pair slots are exceptions:
log2 C(128,4) = **23.35 bits**. If arm B was fixed by design,
log2 C(64,4) = **19.28 bits**. Observed: all 4 in arm B
(k = 18, 23, 44, 47); under uniform choice from 128 slots,
P(all in one specified arm) = C(64,4)/C(128,4) ≈ **0.060** —
suggestive of design, not conclusive. Within-pair orientation:
≤ 4 bits if free.

## 4. H(regular), H(exceptions), H(complete)

Capacity upper bounds (uniform-choice assumptions):

- H(regular pairs) ≤ **1352.8 bits** (distinct-orbit model).
- H(exception pairs) ≤ 23.35 (position) + 4 (orientation) + identity
  term (0 to 87.09 by pool assumption) ⇒ **27.4 to 114.4 bits**.
- H(complete image) ≤ H(regular) + H(exceptions) ≈ **1380–1467 bits**
  of structural capacity.

But **actual entropy is bounded by the generation process**, not by
capacity. If the author generated the board deterministically from a
256-bit scalar/nonce (plus fixed design choices), then
H(board) ≤ 256 + (author's free design choices), however large the
capacity. Conversely, capacity below 256 would have *refuted* a
board-only encoding; capacity far above 256 merely permits it.
124/124 proves structural consistency, not information content.

## 5. Comparison with what must be encoded

- Unknown: one scalar. d (or equivalently nonce k, via
  d = (s·k − z)·r⁻¹ mod n with z, r, s public) carries ~**256 bits**.
- Needed average: 256/124 = **2.065 bits per regular pair** if
  regular pairs alone encode it. Capacity is 10–11 bits/pair, so
  there is ~5× headroom: most pair information must be redundancy,
  decoy, or expansion of a shorter seed. Any proposed extraction
  that consumes all 11 bits/pair as independent key material is
  over-counting by ~1100 bits.
- 1 bit/pair (e.g. orientation only) = 124 bits < 256: insufficient
  alone (huanca2's counting point). Even adding maximal exception
  capacity (124 + 114.4 = 238.4) stays below 256; with realistic
  exception identity ≈ 0, 124 + 27.4 = 151.4. So **at least ~2 bits
  per regular pair must be key-bearing**, or the signature/message
  side carries part of the information.
- Signature side: s has 71 significant bits, but s is public and
  constructed; it is a *constraint/check*, not secret entropy. The
  public key likewise verifies a candidate without adding entropy.
  Counting s's 71 bits toward the 256 would be double-counting the
  same unknown.

## 6. Conclusions

1. Capacity is not the bottleneck: ~1353 bits regular + ≤114 bits
   exceptions vs 256 needed. The open problem is identifying the
   encoding, and any encoding must explain ~1100 bits of redundancy.
2. Distinct orbits (P ≈ 4×10⁻⁴ under independence) point to
   without-replacement/permutation-style generation — a real
   structural clue about the author's construction.
3. Exception identity is probably semantic (≈0 data bits);
   exception position (≤23.35 bits) is the plausible channel.
4. Orientation-only or 1-bit/pair readings are information-
   theoretically dead as complete encodings, even with exceptions.
5. Nothing here shows the board *does* encode the scalar; it shows
   where 256 bits could fit and which channels cannot hold them.
