# Experiment #3 H1 — Direct index encoding (spec before test)

Status: SPEC FROZEN 2026-12-29 before any run. Code: `../h1.c`.
Not run locally (CI-only law); parent integrates into selective CI.
No candidate scalar/key/WIF is ever printed — HIT/MISS + family label only.

## Inputs (fixed)

- Transcription: seat 002 + seat 114 diffs + ninja medium-light tone
  kept (pos 251), as seat 161/162.
- Pos 189 reading is a family axis, not an assumption:
  `pink` = U+1FA77 idx 145 (formula prediction, UNVERIFIED),
  `red` = U+2764 idx 144 (both transcriptions; grey evidence favours red).
- Emoji 17.0 emoji-test fully-qualified CLDR order, 0-based, FE0F stripped.
- 124 regular within-arm pairs (k ↔ 127−k per arm); 4 exception pairs
  arm B k = 18, 23, 44, 47 excluded from the regular sequence, used
  only for the explicit padding rule in family D2.

## Base sequences (48)

Order × reverse × endpoint × reading:

- Order O1 arm-major: A k=0..63, then B k=0..63 (exceptions skipped).
- Order O2 k-major: for k=0..63, A pair then B pair.
- Order O3 draw order: pairs sorted by draw position of the k-side tile.
- Reverse flag: sequence as-is or reversed. (3 orders × 2 = 6)
- Endpoint: `inner` (k-side idx), `outer` (127−k-side idx),
  `min`, `max` of the two indices. (4)
- Reading: `pink`, `red`. (2)

6 × 4 × 2 = **48 base sequences** of 124 indices each.

## Encoding families (44 per sequence)

All bitstreams are packed MSB-first into bytes; a 256-bit window is
the candidate scalar big-endian. Every candidate is checked both as
nonce k (x(k·G) = r) and as private key d (d·G = target pubkey),
via the same OpenSSL EC logic as `tools/oracle.c`.

- **A. 11-bit concat, MSB per index** (1364 bits): stream transform
  {identity, whole-stream bit-reverse, bitwise invert} × window
  {first 256, last 256, middle 256 at offset 554}. = 9
- **B. 11-bit concat, LSB per index**: transform identity × same
  3 windows. = 3
- **C. XOR-fold** of the A-identity stream into 256 bits:
  {256-bit chunk fold (5 full chunks + 84-bit remainder zero-padded),
  byte fold (stream bytes XORed cyclically into 32 bytes)}. = 2
- **D2. 2 bits/pair** (248 bits): bit source {low2 = idx&3,
  high2 = idx>>9, mid2 = (idx>>4)&3} × 8-bit pad {exception glyphs'
  idx&1 in draw-position order, zero byte} × pad placement
  {at end, at start}. = 12
- **D3. 3 bits/pair** (372 bits): source {low3, high3 = idx>>8} ×
  window {first 256, last 256}. = 4
- **E. Byte stream** (124 bytes): byte {idx&0xFF, idx>>3,
  (idx>>2)&0xFF} × window {first 32, last 32, middle 32 at byte 46}. = 9
- **F. Arithmetic scalars** mod curve order n: {Σidx,
  Σ(i+1)·idx, Σ(124−i)·idx, Σidx², Π(idx+1) mod n}. = 5
  (Low-entropy by construction; included as the direct-arithmetic
  control, not as a plausible channel.)

9+3+2+12+4+9+5 = **44 encodings/sequence**.

## Attempt count (pre-registered)

48 sequences × 44 encodings = **2,112 generated candidates**,
each checked as k and as d = **4,224 oracle checks**.
Program also deduplicates by candidate bytes and reports unique
count; duplicates are checked once. A HIT prints only the family
label (order/endpoint/reading/encoding/role), never the scalar.

## Dead-family boundary

Not rerun: 1-bit/pair (information-dead, seat 162), sel9,
old k-stream byte windows (seats 013/014/017/018 — those were
pre-mirror glyph/codepoint streams, not 11-bit pair-index streams),
H-point families, Klein-4. H1 tests only direct functions of the
124 pair indices established in seat 161.

## Interpretation rule (fixed in advance)

- HIT as k or d under a named label = reproducible derivation
  candidate; parent/user gate before any further step.
- All MISS = this finite family is dead; no post-hoc window,
  offset, or transform additions under H1. New ideas need a new
  spec (H2–H5 tracks or a new seat).

## Implementation

`../h1.c` (C, OpenSSL EC, link `-lcrypto`): parses transcription +
Emoji 17.0 emoji-test (argv as seat 162: plain path or `17.0=path`
among args), builds the 124 pairs per reading, enumerates exactly
the family above, deduplicates candidate bytes, checks each unique
candidate as k and as d with oracle-identical logic. Output is
HIT lines (label only) plus
`H1 generated=2112 unique_checked=<n> oracle_checks=<2n> hits=<h>`
and `H1 VERDICT: HIT_FOUND|FAMILY_DEAD`. Suggested CI compile:
`cc -O3 -march=native -o /tmp/h1 experiments/164-nonce-encoding/h1.c -lcrypto`
then run with transcription.csv + emoji-test 17.0 file.
Result: pending parent CI run — not run locally.
