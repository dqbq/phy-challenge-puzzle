# Experiment #2 — Independent verification of seat 161

Role: independent verification. Verdict: **CONFIRMED, with caveats below.**
No commit/push/CI by this seat (parent integrates). No Python used
(awk + curl for extraction, Lean for the second implementation).

## Independent extraction (not via run.c)

- Downloaded Unicode Emoji 17.0 `emoji-test.txt`; sha256
  `1d8a944f…acda` — matches FINDINGS.md pin exactly.
- awk re-implementation of the index rule (fully-qualified, file
  order, 0-based, FE0F stripped from key, first occurrence wins):
  fully-qualified total **3944** = result.json `list_size`.
- Spot indices, all matching seat 161's claims:
  ninja medium-light (1F977 1F3FC) **1189**; man gesturing OK light
  **726**; pink heart (1FA77) **145**; red heart **144**;
  woman cook medium-dark **951**.
- Exception indices, all ≥ 2048 as claimed: ❓3559 🧮3281,
  🔑3373 🔓3370, ⚠️3463 🪙3315, 🧩3164 💡3294.

## Lean second implementation (`../Verify.lean`, core only)

Independent bit-reversal (structural recursion on width, unlike
run.c's loop and Oracle.lean's explicit extraction). Proves:
partner involution + range on all 2048 values; ninja pair
726↔1189; pink-heart pair 951↔145; red-heart counterfactual fails
both directions; exception geometry (k = 18/23/44/47, partner
127−k, draw positions 2(k+1) and 258−pos); all exception indices
≥ 2048; 128−4=124 eligible arithmetic. Awaiting parent CI to
machine-check (this seat did not run CI per instructions).

## run.c audit

No hardcoded pass in the measurement path: verdict derives from
measured `best` over 20,160 candidates; pair counting is 64+64
unique within-arm pairs, no double-count; hash map does full
sequence comparison on collision (open addressing, load
3944/32768), so collisions cannot alias distinct sequences;
eligible counting excludes missing/≥2048 on either side, and since
matches ≤ eligible, reaching 124 matches forces eligible ≥ 124 —
with result.json eligible=124 and mismatches=[], the 124/124 claim
is exactly what was measured, no hidden excluded regular pair.

Issues found (none change the measured result):

1. **Verdict threshold looseness (logic):** `best >= 124` prints
   REPRODUCED even in a hypothetical 124-matches/128-eligible run
   with 4 mismatches. Actual run was 124/124, but the printed
   verdict alone is weaker than the claim. Recommend requiring
   `matches == eligible && eligible == 124`.
2. **Circularity caveat (interpretation):** the "corrected"
   transcription is hardcoded data derived from the 122/124
   mismatch report. Pink heart at pos 189 is a formula prediction
   assumed into the input, not yet image-verified; 124/124 proves
   structural consistency of that reading, not independently that
   the tile *is* a pink heart. (Ninja tone is stronger: seat002's
   original reading, restored.)
3. **Robustness:** arm arrays `arm_a[128]`/`arm_b[128]` are filled
   before the size check — a malformed CSV with >128 same-arm rows
   overflows. `identical` row count is decremented per diff, not
   compared. Variant application assumes CSV rows are in index
   order (`pos-1`). Sequences >10 codepoints silently truncate.
   Map has no full-table guard (unreachable at current sizes).
4. First-wins duplicate handling under FE0F stripping: if two
   fully-qualified entries differed only by FE0F, the earlier index
   silently wins. No such pair affects the measured tiles
   (independent awk extraction with same rule agreed on all spots).

## Bottom line

124/124 reproduces under independent index extraction and an
independent Lean partner implementation for every checkable anchor
(corrected pairs, exceptions, list size, file hash). Full-table
Lean recomputation of all 124 pairs was not embedded; the anchors
plus involution cover the formula, pairing, eligibility and both
corrections. Remaining risk is interpretive (pink-heart identity),
not arithmetic.
