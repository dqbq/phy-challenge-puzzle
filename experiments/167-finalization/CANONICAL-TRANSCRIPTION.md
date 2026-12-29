# Canonical transcription revision (seat 167, Track 1)

Status: revision document only. Seat 002 CSV
(`experiments/002-emoji-transcription/transcription.csv`) is
**not overwritten**; this file defines the canonical reading
as seat002 + the revisions below. Verification instrument:
`track1.c` (CI-only, not run locally by the author of this
document). No key/WIF/scalar anywhere in this seat.

## Pinned configuration (seat 161, unchanged)

- Unicode Emoji 17.0 `emoji-test.txt`
  (sha256 `1d8a944f88d7952f7ef7c5167fef3c67995bcae24543949710231b03a201acda`),
  fully-qualified CLDR order, 0-based index, strip FE0F.
- Within-arm pairing: arm position k ↔ 127−k (64 pairs/arm,
  128 total). Formula: `idx(partner) = 2047 − bitrev11(idx)`.
- Eligible (both indices < 2048): 124 pairs. Exceptions: 4.

## Canonical reading

Base: seat002 transcription (256 tiles, arms A/B 128 each),
with seat114 revised codepoints applied at positions
9, 30, 52, 78, 171, 187, 243, 244, 255 (tone/FE0F/pair
revisions; table in `track1.c`), and:

- **pos 251: ninja medium-light tone** `1F977 1F3FC`, idx 1189.
  Seat002 reading kept; seat114's revision to default tone is
  rejected. Independently supported (seat 162): this is a
  transcription correction with evidence outside the formula,
  and it satisfies its pair (pos 5, idx 726).
- **pos 189: red heart** `2764 FE0F`, idx **144**.
  NOT pink heart `1FA77` (idx 145). Pink was only ever the
  mirror formula's prediction, with zero independent support
  (both transcriptions read red). Independent image evidence
  now supports RED (below).

## Counts — read carefully

- **Independent evidential core: 122/124.** This is the
  pre-correction seat114-variant result and remains the
  honest statement of independent evidence for the formula
  (seat 162 adversarial). Chance ≈ 10^-404; decisive.
- **Canonical revision count: expected 123/124 matched,
  1 mismatch** — the ninja correction (independently
  supported) repairs pair 5/251, leaving exactly one failing
  pair. `track1.c` measures this in CI; until that run is
  green, 123/124 is a prediction of this document, not a
  measured result. Do not cite it as measured before CI.
- **124/124 must not be cited** for the canonical reading:
  it required relabelling pos189 pink against the image
  evidence. 124/124 remains true only of the formula-forced
  variant (seat 161), which is not the canonical transcription.

## The one failing pair: 67 / 189

- pos 67 (arm A): woman cook, medium-dark tone
  `1F469 1F3FE 200D 1F373`, idx 951, high confidence.
- pos 189 (arm A): red heart `2764 FE0F`, idx 144.
- Formula predicts partner idx **145** (pink heart);
  observed 144 — **fails by exactly 1**.
- Reverse: red heart's predicted partner is idx 1975
  (person swimming, medium-dark), not woman cook.
- Open alternatives, none assumed: (a) pos67 misread —
  woman cook vs person swimming are visually distinct and
  pos67 is high-confidence, but the blind-crop check is
  still owed (plan in seat166 R5 report §4); (b) author
  error placing adjacent-index red instead of pink;
  (c) nonstandard rendering pipeline darkening a pink tile
  (grey evidence cannot exclude author intent). Until pos67
  is blind-checked, this pair stays an open single failure,
  and downstream families must declare their pos189 reading.

## Pos189 RED evidence (independent of formula)

1. Seat 163 blind gate: crop at centre (1085,233) in the
   2048×2048 image (`crop-pos189.png`), located among the 6
   heart tiles; other hearts match transcription (black 226,
   mending 95, ribbon 250, growing 194, heart-hands 208).
   Two blind reviewers split: pink 65% vs red 75%.
   Grey measurement (C, CI 52456510591): pos189 median 90;
   black ref 21; red-based mending 101, growing 109,
   ribbon 130. No pink reference tile exists on the board.
2. Seat 166 R5: frozen decision rule from synthetic bands
   (red ≈60–142, pink ≈156–212 across Rec601/709/average/
   lightness; Rec601 red 63–133, pink 166–212):
   median <135 → RED, >155 → PINK. CI 52458375067 GREEN:
   pos189 median **90**, stable across r16/24/32
   (90/90/87), p75 103 — below the pink band floor.
   Verdict **RED**.
3. Limits: this proves the rendered grey is incompatible
   with a pale-pink source under standard desaturation. It
   does not prove author intent, and says nothing about
   nonce encoding. Synthetic pipeline ≠ author's pipeline
   is the residual caveat.

## Exception pairs (all arm B, indices ≥ 2048)

| k | positions | glyphs | idx |
|---|-----------|--------|-----|
| 18 | 38 / 220 | ❓ red question mark `2753` / 🧮 abacus `1F9EE` | 3559 / 3281 |
| 23 | 48 / 210 | 🔑 key `1F511` / 🔓 unlocked `1F513` | 3373 / 3370 |
| 44 | 90 / 168 | ⚠️ warning `26A0 FE0F` / 🪙 coin `1FA99` | 3463 / 3315 |
| 47 | 96 / 162 | 🧩 puzzle piece `1F9E9` / 💡 light bulb `1F4A1` | 3164 / 3294 |

No renumbering/offset brings these under the mirror relation
(seat 162 exhaustive check). They are exceptions, not
transcription errors, under the canonical reading.

## Rules going forward

- Cite transcription as: 122/124 independent core;
  canonical revision pos189=red, pos251=ninja medium-light;
  sole failing pair 67/189 (off by 1); pos67 blind check owed.
- Any family using pos189 must state red (canonical) vs
  pink (formula-forced) explicitly; pink results are not
  ground truth.
- Seat002 CSV stays as the archival base; revisions live in
  this document + `track1.c` diff table, never by overwriting.
