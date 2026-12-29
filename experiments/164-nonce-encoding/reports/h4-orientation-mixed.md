# H4 Orientation + H5 Mixed — specification (written before test)

Track: Experiment #3, seat 164. Implementation: `../h4.c` (C only,
OpenSSL EC check embedded, same constants as `tools/oracle.c`).
Not run locally; CI-only. No candidate scalar is ever printed —
only family name, attempt count, HIT/MISS.

## Inputs and pair enumeration (fixed)

- Corrected transcription (seat 161: seat114 diffs, ninja tone kept,
  pink heart pos 189 — pos 189 still unverified, flagged).
- Emoji 17.0 fully-qualified CLDR order, 0-based, FE0F stripped.
- Pairs enumerated arm A k=0..63 then arm B k=0..63, pair = arm
  positions (k, 127−k); the 4 exception pairs (either idx ≥ 2048)
  are excluded from the 124 regular pairs and used only where a
  family explicitly says so. Inner tile = position k (smaller draw
  index), outer = 127−k. `idx` = inner tile index,
  `pidx = 2047 − bitrev11(idx)` = outer index (asserted in code;
  run aborts if the 124/124 structure does not hold).

## Orientation definitions (3, fixed)

- `cmp`: 1 iff idx > pidx (inner tile is the larger orbit member).
- `msb`: bit 10 of idx.
- `lsb`: bit 0 of idx.

Note: orientation alone is 124 bits; with the 4 exception pairs at
most 238.4 bits total (seat 162) — 1-bit/pair alone is dead and is
NOT tested as a standalone scalar. Every family below carries
≥2 bits/pair or the full index.

## Families (finite, fixed before seeing results)

Bitstreams are packed MSB-first into 32 bytes unless a variant says
otherwise. Each candidate is checked as nonce k (x(k·G) = r) and
as private key d (d·G = target pubkey).

- F1 `ori+bit0`: per pair 2 bits [ori, bit0(idx)] = 248 bits, then
  8 exception bits: per exception pair (k ascending) [cmp, bit0 of
  inner exception idx]. Total exactly 256.
- F2 `ori+bit10`: same with bit10(idx) instead of bit0.
- F3 `interleave`: per pair 12 bits [idx as 11 bits MSB-first, ori];
  1488-bit stream; candidate = first 256 bits, and separately
  last 256 bits.
- F4 `concat`: ori stream (124 bits) followed by low-2-bits-of-idx
  stream (248 bits), first 256; and the reverse concatenation.
- F5 `mixed-radix`: Horner accumulation mod n (curve order):
  acc = acc·4096 + (idx·2 + ori) over the 124 pairs; and
  acc = acc·4 + (ori·2 + bit0(idx)) then acc·256 + exception byte
  (exception cmp bits as high nibble, exception bit0s as low).
- F6 `ori-xor-index`: per pair byte = (idx>>3) XOR (ori ? 0xFF:0x00)
  for first 32 pairs; and low byte idx&0xFF XOR mask likewise.

Variants applied to F1–F4, F6 (not F5): stream bit-reversed;
orientation complemented; byte order reversed. That is ×8 per
family-orientation combination where applicable.

## Attempt count (exact, computed in code and printed)

Orientations 3 × [F1 8 + F2 8 + F3 2·8 + F4 2·8 + F6 2·8] +
orientations 3 × F5 2 = 3×64 + 6 = 198 candidates, each checked
2 ways (k and d) = 396 oracle checks. No other candidates.
Any hit must reproduce in an independent implementation before
being claimed; a miss kills exactly these families, nothing more.

## Implementation note

`h4.c` asserts the 124/124 structure before testing (aborts
otherwise), embeds the oracle constants, and prints only
`{candidates, oracle_checks, hits, verdict}` plus HIT family/ori
names if any. Build needs `-lcrypto` (OpenSSL), like
`tools/oracle.c`. Not run locally per CI-only law; parent
integrates into CI (selective, changed-only).

## Dead-hypothesis check

Not rerun: 1-bit/pair alone, Klein-4 geometry, s/H byte relations,
sel9/k-stream families. Orientation-as-sole-channel was already
information-theoretically dead (seat 162); here orientation is
only tested combined with index bits (≥2 bits/pair).
