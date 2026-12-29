# Experiment #4 Track C — Combined artifact / nonce representation

Spec written BEFORE any test run (2026-12-29). C only
(`trackc.c`), CI-only execution, no Python, no commit by track.
Dead families NOT rerun: direct index, permutation/rank,
orientation/mixed, simple PRNG/LCG (Experiment #3, hits 0).

## Premise change

Drop the assumption that the nonce is built from the 124 indices
alone. Candidates here are built from **combined artifacts**
(message, signature, pubkey, board) or from external artifacts
with the board acting only as validator/checksum. Small `s`
(71 significant bits) does NOT imply small/71-bit `k`:
`s = k^-1 (z + r d) mod n`; no representation assumption is made.
Every candidate is checked both as `k` (`x(kG) = r`) and as `d`
(`dG =` published pubkey). HIT + family label only; scalars are
never printed. Hashing is used only where the signature itself
defines it (Bitcoin message digest for `z`), not as an encoding.

## Inputs (pinned)

- Board: seat-002 transcription + seat-114 diffs + ninja tone,
  Emoji 17.0 fq indices, strip FE0F (seat 161 configuration).
  Pos 189 tested as BOTH pink (145, formula) and red (144,
  grey-favoured) where board data enters; gate unresolved.
- External scalars E = {r, s, z, Qx, HASH160, community-point-x}
  (last is unconfirmed lead, included as data, not trusted).
  `z` from exact signed text (seat 116: four blank-line joins,
  no trailing newline), Bitcoin signed-message double-SHA256.
- Exception data: k in {18,23,44,47}, arm-B positions
  {19,24,45,48,81,84,105,110} (1-based), object indices >= 2048.

## Enumerated families (finite, pre-registered)

- **F1 external algebra** (board-free): singles/neg/inverse of E
  (18); `aX + bY mod n`, a,b in {-2,-1,1,2}, X!=Y ordered (480);
  `X * inv(Y) mod n` ordered (30); `X * Y mod n` unordered (15).
  Subtotal 543. Rationale: if the secret lives in the signature/
  message layer ("everything in the first post"), a short modular
  relation is the "basic computer science + modular arithmetic"
  derivation the author described; board would be verifier only.
- **F2 board x external layer**: board window W = first/last
  256 bits of 11-bit index concat, arm-major, inner/outer
  endpoint, pink/red pos-189 reading (8 windows, inner pair
  identical under both readings; window alone is dead H1,
  combination is new).
  `W xor/add/sub {z,r,Qx}` (72); `W xor/add (s << {0,92,185})`
  (48). Subtotal 120.
- **F3 exception-guided extraction**: byte streams {signed text,
  corrected signature b64 ascii, r||s bytes, pubkey||HASH160};
  32 bytes at `(b + a*i) mod len`, stride a in exception arm-B
  positions {19,24,45,48,81,84,105,110}, start b in
  {0,18,23,44,47}, forward/reverse. 4*8*5*2 = 320.
  Rationale: exceptions as pointers into other artifacts
  (validation-marker / index-into-message role), not as bits.
- **F5 s-layer**: `t*s`, `t*inv(s) mod n` for t in E plus message
  numbers {2026,605,2048,256,124,128,17,11,8,4}. 32 generated
  (global dedupe applies).
- **F4 board-as-checksum predicates** (no candidates): board
  aggregates {sum idx, xor idx, sum idx^2, sum exception idx,
  sum exception k, sum inner idx} compared against low/high
  11/16/32 bits of each E scalar: 6*3*2*6 = 216 comparisons.
  If the board checksums an external secret, some aggregate
  should match a slice of it far above chance (expected matches
  ~216 * 2^-11 ~ 0.1 at the widest slice, less at 16/32).

Generated candidates: 543+120+320+32 = **1015** before dedupe,
each checked as k and as d (<=2030 oracle checks).

## Controls

- Negative control: F1 rerun with `z` perturbed by 1 bit
  (543 candidates); expected hits 0. A control hit would
  invalidate the harness, not solve the puzzle.
- Harness self-check: candidate 1 must MISS both roles.
- False-positive expectation: ~2030 * 2^-255, negligible;
  any HIT is conclusive, any MISS kills only these families.

## Interpretation limits

MISS refutes only the enumerated families. It does not prove
the board carries the secret, nor that it does not. F4 matches
at 11-bit width alone are weak evidence (multiple comparisons);
16/32-bit matches would be the signal worth expanding.
