# Experiment #2 — Signature relationship role

Date: 2026-12-29. Method: C analyzer (shell/C only, no Python),
Emoji 17.0 emoji-test.txt sha256
`1d8a944f88d7952f7ef7c5167fef3c67995bcae24543949710231b03a201acda`
(matches seat 161 pin), fully-qualified CLDR order, 0-based, strip
FE0F, corrected transcription (seat114 variant + ninja tone + pink
heart). Mirror check inside analyzer: 124/124. No nonce candidates
generated, no key/WIF. Dead families in ANALYSIS.md not rerun
(sel9/s-permutation, k-stream windows, H-y closure stay dead).

## Exception pairs: exact indices

| k (arm B) | positions | glyphs | idx | sum | diff | idx mod 2048 |
|---|---|---|---|---|---|---|
| 18 | 38/220 | ❓/🧮 | 3559/3281 | 6840 | −278 | 1511/1233 |
| 23 | 48/210 | 🔑/🔓 | 3373/3370 | 6743 | −3 | 1325/1322 |
| 44 | 90/168 | ⚠️/🪙 | 3463/3315 | 6778 | −148 | 1415/1267 |
| 47 | 96/162 | 🧩/💡 | 3164/3294 | 6458 | +130 | 1116/1246 |

- No shared pair transformation: sums/diffs/xors (310, 7, 372, 130)
  all differ; mod-2048 values do not satisfy the mirror formula
  (consistent with huanca2's offset search). Clean negative.
- 🔑/🔓 are near-adjacent in the list (3373/3370, xor 7) — expected
  for semantically related objects in CLDR grouping, not evidence
  of encoding. Other pairs are 130–278 apart.
- k values 18, 23, 44, 47: gaps 5, 21, 3; sum 132, xor 6. No
  arithmetic progression, no match to s bytes or H bytes (below).
  Draw positions sum to 258 each — forced by arm-B geometry
  (pos = 2k+2 and partner 2(127−k)+2), not information.
- Ordering by k gives first-member idx 3559, 3373, 3463, 3164 and
  second-member 3281, 3370, 3315, 3294: neither monotone nor a
  simple permutation pattern (rank orders 4-2-3-1 and 1-4-3-2).

## 124 free indices: structure

Free index = first member (k<64) of each regular pair, arms A then B.

- **All 248 regular tile indices are distinct** (124 free + 124
  partners, union 248/248, no partner coincides with a free index).
  Under uniform sampling with replacement from 2048 values,
  P(no duplicate among 124 free) ≈ e^−3.72 ≈ 2.4%. So the board was
  almost certainly constructed with distinct emojis (sampling
  without replacement), which slightly reduces capacity vs
  124×11 bits (see information role) but is not itself a channel.
- Bit counts (bits 0–10, n=124, expect 62±5.6): 70, 75, 73, 56,
  62, 60, 67, 61, 71, 64, 57. Largest deviation bit1=75 (+2.3σ);
  with 11 bits examined this is within multiple-comparison noise.
  No bit is fixed or near-fixed. Clean negative for a bit-channel.
- Mean 1010.3 (expect 1023.5), min 11, max 2044, xor 1478,
  sum 125280. Nothing exact (sum is not a round number in hex:
  0x1E9C0). Mod 2–32 all residues present; mod 64: 53/64 residues,
  mod 128: 81/128, mod 256: 104/256 — all consistent with uniform
  (expected distinct for 124 draws mod 256 ≈ 98; observed 104,
  explained by without-replacement distinctness).
- Exception idx−2048 values: only 🧩 1116 coincides with a free
  index. Expected coincidences ≈ 8×124/2048 ≈ 0.48; observing 1
  is unremarkable. Coincidence, not a relation.

## s 9 bytes vs image structure

s significant bytes: 5b 89 0b 29 2b a1 ab d9 b1
(91, 137, 11, 41, 43, 161, 171, 217, 177).

- As free-index values: only 0b=11 appears (it is the minimum free
  index, arm B). Expected hits ≈ 9×124/2048 ≈ 0.54. One hit is
  chance-level. Clean negative.
- As exception k values (18/23/44/47): no match. As exception
  positions (38,48,90,96,162,168,210,220): no match (90 vs 91 is
  off by one; 41/43 bracket k=44 — post-hoc near-misses, not
  relations).
- sel9 position-selection role of s bytes is already dead
  (seats 021/022/023/026/027); not rerun.

## H point vs s / exceptions

H = 031dffd7ff0d400f0afcc3fdcefc0d400f0da10f3a390f77ff0d400f68fe0d080f
(seat 003 construction, role open).

- Byte repeats in H: 0f×6, 0d×5, 40×3, ff×3, fc×2 — a consequence
  of the inside-out low-byte construction, already known.
- s bytes inside H: only a1 appears (offset 18). Expected ≈
  9×33/256 ≈ 1.16 distinct-value hits. Chance-level. Clean
  negative.
- No exception k/position/idx-mod-256 value matches an H byte
  pattern beyond chance (checked k and positions against H byte
  set; idx mod 256 = 231/209, 45/42, 135/243, 92/222 — none in H
  except none; H byte set is {03,08,0a,0d,0f,1d,39,3a,40,68,77,
  a1,c3,ce,d7,fc,fd,fe,ff}).

## Verdict

No reproducible mathematical relationship found between exception
ordering/indices, s bytes, H bytes, and the 124 free indices,
beyond (1) forced arm geometry, (2) CLDR semantic adjacency of
🔑/🔓, and (3) without-replacement distinctness of all 248 regular
indices. The signature side (s, H) and the image side (exceptions,
free indices) show no exact bridge in the quantities tested.
This does not touch the nonce-derivation question: if a bridge
exists, it is not a byte/value coincidence of these forms.
