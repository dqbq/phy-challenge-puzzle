# Experiment #2 — Geometry role report (exception tiles)

Date: 2026-12-29. No Python used; arithmetic by awk/shell, shown below.
No key/WIF material. Main/ANALYSIS.md untouched.

## Measured vs model — read this first

- **Measured (repo record):** seat 016 proved the image geometry is a
  sqrt phyllotaxis spiral, winding sign −1, 240/256 cells covered,
  Spearman(n, radius) = 0.9978 (seats 016/024/030). Draw order is
  in-out, arms alternating: arm A = odd draw positions, arm B = even.
- **Not in repo:** the fitted constants (centre, θ₀, scale, offset p1)
  were never published as constants (seat 038 says so explicitly), and
  no per-cell centroid CSV is committed. So **absolute pixel
  coordinates cannot be stated from repo data**; everything below is
  model-relative: radius ∝ √n, angle θ(n) = θ₀ − n·137.507764°
  (golden angle, sign −1), n = draw position − 1. Relative radii and
  angular differences are exact under the proven model family;
  absolute angles carry the unknown θ₀.

## The 8 exception tiles

All 8 are arm B. Within-arm pair index k (B position 2k+2, partner
256−2k; position sum 258 for every B pair, 256 for every A pair).

| pair k | positions | glyphs (codepoints) | n | r/rmax=√(n/255) | θ−θ₀ (mod 360°) |
|---|---|---|---|---|---|
| 18 | 38 | ❓ U+2753 | 37 | 0.3809 | 312.21° |
|    | 220 | 🧮 U+1F9EE | 219 | 0.9267 | 125.80° |
| 23 | 48 | 🔑 U+1F511 | 47 | 0.4293 | 17.14° |
|    | 210 | 🔓 U+1F513 | 209 | 0.9053 | 60.88° |
| 44 | 90 | ⚠️ U+26A0 U+FE0F | 89 | 0.5908 | 1.81° |
|    | 168 | 🪙 U+1FA99 | 167 | 0.8093 | 76.20° |
| 47 | 96 | 🧩 U+1F9E9 | 95 | 0.6104 | 256.76° |
|    | 162 | 💡 U+1F4A1 | 161 | 0.7946 | 181.25° |

No skin tones on any exception tile; only ⚠️ carries FE0F (the
strip-FE0F normalization of seat 161 applies to it, and it still
fails the formula because its index is ≥2048, not a normalization
issue). All 8 are single-codepoint object glyphs, unlike the regular
tiles which are overwhelmingly people/face sequences with tones.

## Pair orientation (partner relative to tile)

Draw-index gap for a B pair is 254−4k; angular difference
Δθ = −(254−4k)·137.507764° mod 360°.

| k | Δn | Δθ (partner − tile) | min angle | radius ratio √(n′/n) |
|---|---|---|---|---|
| 18 | 182 | 173.59° | 173.59° | 2.433 |
| 23 | 162 | 43.74° | 43.74° | 2.109 |
| 44 | 78 | 74.39° | 74.39° | 1.370 |
| 47 | 66 | 284.49° | 75.51° | 1.302 |

Comparison: over all 64 B pairs (k=0..63) the min-angle between
partners has mean 89.41°, min 3.62°, max 176.94° (awk over the model
formula). The exception pairs are **not** angularly special as a set:
one near-antipodal (173.59°, k=18), three ordinary (43.7–75.5°).
Mirror pairing is an index-algebra relation, not a geometric
reflection: partners are neither opposite across the centre nor at
equal radius (radius ratios 1.30–2.43, forced by k<64 inner tile vs
outer partner). Any "mirror" reading is in emoji-list index space,
not image space. This matches seat 161: pairing is within-arm in
draw order, and geometry only supplies the draw order.

## Structure in k ∈ {18, 23, 44, 47}

- All four k < 64: the first-listed exception tile is always the
  inner member of its pair (partners at 127−k = 109, 104, 83, 80).
  This is a labelling consequence, not evidence: every pair has
  exactly one member with k<64.
- All four pairs in arm B, none in arm A. If exception placement were
  arm-random, P(all 4 same arm) = 1/8, P(all B specifically) = 1/16.
  Weak-to-moderate evidence of deliberate arm choice; not decisive
  alone (one 1-in-16 event among many possible patterns).
- Sorted gaps: 18, 23, 44, 47 → gaps 5, 21, 3. Two close pairs
  (18,23) and (44,47) separated by a wide gap. Cross-sums:
  18+47 = 65, 23+44 = 67 — near 64 but not equal, no exact
  complementarity (would be 64/64 or 127/127).
- Binary (7-bit): 0010010, 0010111, 0101100, 0101111.
  XORs: 18⊕23 = 5, 44⊕47 = 3, 18⊕47 = 61, 23⊕44 = 59.
  No Klein-4 closure: {18,23,44,47} under XOR with any fixed mask
  does not form a 4-group (e.g. 18⊕23⊕44 = 49 ∉ set; a Klein-4
  coset needs a⊕b⊕c = d, here 18⊕23⊕44=49, 18⊕23⊕47=54,
  18⊕44⊕47=61, 23⊕44⊕47=56 — none in set). So the exception
  positions do **not** form a Klein-4 square in k-space; Ezkurdim's
  Klein-4 question (#129) is not answered by exception placement.
- bitrev7(k): 36, 116, 26, 122 — no obvious pattern, none equals
  another exception k or 127−k of one.
- k mod 8: 2, 7, 4, 7; k mod 16: 2, 7, 12, 15. No shared residue.
- Radial bands: inner exception tiles at r/rmax 0.38–0.61 (middle
  band), partners 0.79–0.93 (outer band). No exception tile in the
  innermost 37 draw positions or the outermost 36 — consistent with
  k ∈ [18,47] avoiding both extremes, but with 4 samples this is
  also consistent with chance (P(all 4 k in [18,47] | uniform k<64)
  = (30/64)^4 ≈ 0.048 — suggestive, post-hoc, do not over-claim).

## Independent or one transformation?

Geometry gives no evidence the 4 pairs share a geometric
transformation beyond the same within-arm pairing every regular pair
has: angular differences, radius ratios and k residues are all
ordinary draws from the regular-pair distribution. The one
non-ordinary geometric fact is **arm concentration** (all B) plus
the identity fact (all object glyphs, no tones) from seat 161.
If the exceptions encode information geometrically, it is in
*which* k values were chosen (4 choices from 64 B-pairs:
C(64,4) = 635,376 ≈ 19.3 bits if uniform) and/or glyph identity —
not in pair orientation, which is fully determined by k.

## Limits / next measurement

- Absolute centroids need the seat-016 fit constants or a C
  re-extraction; repo has neither committed. A C centroid extractor
  (PNG decode + blob centroids) is the missing instrument if pixel
  coordinates are ever needed; model-relative geometry above does
  not need it.
- θ₀ unknown ⇒ absolute angular positions are θ−θ₀ only.
- Radius model r ∝ √(n+p1) with unpublished p1: r/rmax values use
  p1=0; small p1 shifts inner radii slightly, ratios/order unchanged.
