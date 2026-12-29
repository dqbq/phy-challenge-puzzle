# Experiment #2 — Unicode / Exception Analysis (seat role report)

Date 2026-12-29. C/shell/awk only, no Python. Source:
`https://www.unicode.org/Public/17.0.0/emoji/emoji-test.txt`,
sha256 `1d8a944f88d7952f7ef7c5167fef3c67995bcae24543949710231b03a201acda`
(matches seat 161 CI log). Fully-qualified entries in file (CLDR)
order, 0-based index, FE0F stripped for lookup: 3944 entries.

## The 8 exceptional glyphs

| draw pos | glyph | codepoints | fq idx | idx−2048 | group / subgroup | emoji ver | FE0F/tone |
|---|---|---|---|---|---|---|---|
| 38 | ❓ red question mark | 2753 | 3559 | 1511 | Symbols / punctuation | E0.6 | none |
| 220 | 🧮 abacus | 1F9EE | 3281 | 1233 | Objects / computer | E11.0 | none |
| 48 | 🔑 key | 1F511 | 3373 | 1325 | Objects / lock | E0.6 | none |
| 210 | 🔓 unlocked | 1F513 | 3370 | 1322 | Objects / lock | E0.6 | none |
| 90 | ⚠️ warning | 26A0 FE0F | 3463 | 1415 | Symbols / warning | E0.6 | FE0F only |
| 168 | 🪙 coin | 1FA99 | 3315 | 1267 | Objects / money | E13.0 | none |
| 96 | 🧩 puzzle piece | 1F9E9 | 3164 | 1116 | Activities / game | E11.0 | none |
| 162 | 💡 light bulb | 1F4A1 | 3294 | 1246 | Objects / light & video | E0.6 | none |

No skin tones among the 8. Only ⚠️ carries FE0F in its
fully-qualified form (the pinned lookup strips it anyway).

Binary (12-bit) / residues:
❓3559=110111100111, 🧮3281=110011010001, 🔑3373=110100101101,
🔓3370=110100101010, ⚠️3463=110110000111, 🪙3315=110011110011,
🧩3164=110001011100, 💡3294=110011011110.
All 8 have top bits `11` (idx in 3072..4095, actually 3164..3559).
mod 2: five odd (❓🧮🔑⚠️🪙), three even (🔓🧩💡).

## Pair arithmetic (within-arm pairs)

| pair | idx a/b | sum | b−a | a xor b |
|---|---|---|---|---|
| ❓/🧮 | 3559/3281 | 6840 | −278 | 310 |
| 🔑/🔓 | 3373/3370 | 6743 | −3 | 7 |
| ⚠️/🪙 | 3463/3315 | 6778 | −148 | 372 |
| 🧩/💡 | 3164/3294 | 6458 | +130 | 130 |

No constant sum, difference, or xor. 🔑/🔓 are near-adjacent in the
list (Δ=3, same subgroup lock) — the only semantically/list-local
pair. Others span subgroups/groups.

## Single-transformation tests (C, exhaustive over stated space)

- Huanca2-style: offset −64..+2048 × width 11/12 × plain/complemented
  bitrev × both directions, requiring all 4 pairs: **0 hits**.
  Confirms his claim.
- ⚠️/💡 (3463/3294) alone under same space: **0 hits** — confirms
  his specific claim. (🧩/💡 alone also 0.)
- Constant-xor / constant-sum forms `b=bitrev12(a)^C`,
  `b=(4095−bitrev12(a))^C`, `b=a^C`, `b=C−a`: none consistent.
- Individual 12-bit mirror `4095−bitrev12(a)=b`: 0/4.
  Plain `bitrev12(a)=b`: 0/4. 11-bit truncated mirror: 0/4.

Two curiosities, flagged not claimed: 🪙 coin idx 3315 is a 12-bit
bit-reversal palindrome (`bitrev12(3315)=3315`), and 🧩 puzzle
idx 3164 is a 12-bit complement-mirror fixed point
(`4095−bitrev12(3164)=3164`). With 8 glyphs drawn from ~900
candidates above 3072, chance occurrence is not negligible; no
conclusion drawn.

## Regular-tile index distribution

Corrected transcription (seat 161) joined to the same list:
256/256 matched. **All 248 regular tiles have idx < 2048**
(max regular idx 2044, draw pos 12); the only tiles ≥2048 are
exactly the 8 exceptions. By group: People & Body 217,
Smileys & Emotion 31, Objects 5, Symbols 2, Activities 1
(the last three groups are exactly the exceptions).

List structure: fq indices 0..2047 = Smileys & Emotion 171 +
People & Body 1877, nothing else. Index 2048 is the first tile
past the boundary (person mountain biking: dark skin tone,
People & Body person-sport) — the 2048 cut falls inside
People & Body, not at a group boundary. Indices ≥2048 contain
People & Body 541, Flags 270, Objects 266, Symbols 224,
Travel & Places 219, Animals & Nature 160, Food & Drink 131,
Activities 85.

So the board's alphabet is exactly: 248 tiles from the
Smileys+People prefix below 2048 (11-bit indices, mirror-closed
by construction), plus 8 object/symbol tiles far above the cut
(3164..3559). The exception status is not marginal — no regular
tile sits near the boundary from above, and no exception sits
just above 2048; the gap 2045..3163 contains no board tile.

## Interpretation limits

- No single index transformation of the tested families maps the
  exception pairs; identity/position encoding remains open
  (geometry/information roles).
- The two fixed-point curiosities (🪙, 🧩) are single-glyph
  properties, not pair relations.
- Nothing here measures information content or nonce relation.
