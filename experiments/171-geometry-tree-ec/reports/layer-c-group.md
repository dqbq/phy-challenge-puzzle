# Experiment #8 Layer C — group operation type-check

## Spec (frozen before test)
Question: does any image-derived result have a *natural* type
(scalar in Z_n, curve point, or named intermediate) such that,
using only naturally arising operands and no arbitrary
coefficient/modulus fitting or candidate enumeration, it meets
x(kG)=r or dG=Q? Falsification: no independently reproducible
scalar/point meeting the signature constraint => crypto
connection rejected (for this layer as specified).

## Operation clue audit
- Username `kTimesG` + PGP plaintext `.`+LF (PUZZLE.md §4,
  2026-06-21; author: hint, not missing character) read as
  k·G is a *hypothesis*, not proof. It names the operation
  type (scalar × generator → point) but supplies no operand:
  neither k nor any image-derived scalar is given by it.
  PGP is also not in the first post (dead as first-post clue,
  seat169 C4), so it cannot carry the derivation alone.

## Type inventory of natural operands
| Object | Type | Source |
|---|---|---|
| G, Q=dG | point | published |
| R=kG, x=r, recid 0 (even y) | point | signature |
| r, s (71-bit), z | scalar | signature/message |
| T(i)=2047-bitrev11(i) | involution on 2048 leaves, 1024 orbits, 0 fixed, popcount(i)+popcount(T(i))=11 | proven board structure |
| 124 orbits / orientations | intermediate (set/permutation) | board |
| exception positions, pair sums 258, pivot 129, gap palindrome 10,42,6,66,6,42,10 | intermediate (integers) | board |
| coin centroid ≈ centre | intermediate (geometry) | image |

No item in the image column is natively a scalar or point.
Every conversion (orbit set → scalar, pivot → coefficient,
tree path → point) requires an encoding choice; all enumerated
choices to date are dead (Exp3–5, snapshot registry), and
inventing a new one here would be arbitrary fitting, banned
by spec. The identity k=(r/s)d+z/s is a tautology of the
signature equation, excluded (seat166 R2).

## Exact tests (layerc.c, CI)
Q on curve; R=(r, even-y) on curve; s_bits=71; T involution,
0 fixed points, popcount complement; exception sums 258;
gap palindrome. Candidates: 0. These verify types/structure
only — they generate no operand.

## Verdict
TYPE_CHECKS_PASS_NO_NEW_OPERAND expected. By the frozen
falsification criterion, the crypto connection is **not
established** at Layer C: the k·G reading correctly predicts
the *shape* of a solution (a scalar whose multiple is R)
but the image, as currently reconstructed, supplies no
natural scalar/point to feed it. Reopening requires Layers
A/B to deliver a named intermediate with a source-grounded,
pre-registered conversion rule — not a fitted one.
