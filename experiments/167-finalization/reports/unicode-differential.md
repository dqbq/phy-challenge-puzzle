# Seat 167 Track 2 — Unicode differential audit

Status: instrument written, **not run locally** (CI-only, standing law).
All differential numbers below that are not already in the seat 161/162
record are to be read from the CI log of `track2.c`; this report freezes
the rule, the sources, and the interpretation before that run.

## Canonical parsing rule (frozen, seat 161 pin)

1. Source file: `emoji-test.txt` for the named Emoji version.
2. Keep only lines whose status field is exactly `fully-qualified`.
   Component / minimally-qualified / unqualified lines are excluded.
3. List order is file order (the CLDR order as published in the file;
   `# group:` / `# subgroup:` headers are tracked for validation but do
   not reorder anything). No sorting by name or codepoint.
4. Index is **0-based**: first fully-qualified entry is index 0.
5. Normalization: strip U+FE0F (variation selector-16) from both the
   list entry sequence and the board tile sequence before lookup.
   Skin tones, ZWJ, gender signs are NOT stripped.
6. On a normalized duplicate, the first occurrence wins.
7. Board transcription for this audit: seat 002 CSV + seat 114 DIFFS
   (10 rows) + pos 251 ninja medium-light tone (`1F977 1F3FC`).
   Pos 189 stays **red heart** (seat 163 grey median 90; seat 166 R5
   frozen rule `<135 → RED`), not the formula-predicted pink heart.
   Expected 17.0 mirror count under this board is therefore
   **123/124 eligible** (pair 67/189 fails by index 1), and any CI
   output claiming 124/124 for this instrument is a bug signal.
8. Mirror eligibility (for the matched-pairs column only): within-arm
   pairing k ↔ 127−k, both indices present and `< 2048`;
   match iff `idx(partner) = 2047 − bitrev11(idx(tile))`.

Group-name handling uses the bounds-checked `copy_group` pattern
(seat 165 fix): an empty or ≥64-byte group name rejects the file
instead of silently truncating; the instrument is written to compile
clean under `-Wall -Werror=format-truncation`.

## Sources and hashes

CI downloads each version from unicode.org
(`https://www.unicode.org/Public/emoji/<v>/emoji-test.txt`, fallback
`https://www.unicode.org/Public/<v>.0/emoji/emoji-test.txt`) and prints
`sha256sum` before running. Hashes recorded in CI on 2026-12-29:

| Version | emoji-test.txt sha256 | entries parsed (all statuses, seat 161) |
|---|---|---|
| 13.1 | `8e3cc312a2a85115184738fa7ed97b3a9b3d0d221ffdaec3b22fd0314a18cd58` | 4590 |
| 14.0 | `ec474be073670aa7ce6dc1de9025b9fbb9b875fc63df815c254a5d1686fc6109` | 4702 |
| 15.0 | `8445f23ac8388e096be19d0262e14fceff856ff52093f2356dc89485f1a853db` | 4733 |
| 15.1 | `d876ee249aa28eaa76cfa6dfaa702847a8d13b062aa488d465d0395ee8137ed9` | 5034 |
| 16.0 | `24f0c534e86cf142e2496953e8f0e46a3e702392911eddcd29c6cced85139697` | 5042 |
| 17.0 | `1d8a944f88d7952f7ef7c5167fef3c67995bcae24543949710231b03a201acda` | 5225 |
| 18.0 | `8f3735cda1f92a779d78af67cf86066bb1f07143dc22f2ac29394d9bc57ab21a` | 5244 |

Note the entry counts are all-status line counts from seat 161's
parser; the fully-qualified list size is smaller (17.0 fq = 3944,
seat 162 verification). `track2.c` prints the fq size per version and
the file's own `# Version:` header, so a mislabelled download is
visible in the log rather than silently trusted.

## Emoji 18.0 official status (checked 2026-12-29, unicode.org)

18.0 is a **released** version, not a draft, at audit time:

- Unicode's release history lists 18.0.0 with formal release date
  **2026-09-16** (https://www.unicode.org/history/publicationdates.html),
  and the Recent Releases page (updated 2026-12-22) lists
  Unicode 18.0.0 components dated 2026-09-16 with UTS #51 rev 31
  (the emoji specification) dated 2026-08-28
  (https://www.unicode.org/releases/).
- The UTC Release Management Group report (2026-10-27) states
  "Unicode 18.0 was released on September 16, according to plan"
  (https://www.unicode.org/L2/L2026/26241r-rmg-report-utc189.pdf).
- One stale artifact: the 18.0.0 summary page still carries a
  "preliminary draft" banner in its indexed text
  (http://www.unicode.org/versions/Unicode18.0.0/). That banner
  contradicts the release history, the releases page, and the RMG
  report; it is treated here as leftover page furniture, not as the
  version's status. The alpha-review page
  (https://www.unicode.org/versions/alpha-18.0.0.html) is likewise
  historical: it warned alpha files would be discarded once 18.0.0
  went final, which it has.
- Content: 9 new emoji characters (19 including skin-tone variants),
  RGI total 3,972. Platform availability lags the standard (expected
  through 2027), which is irrelevant to index arithmetic: the data
  file is final and its hash above is the pin.

Consequence for the puzzle: the board's version cliff (17.0 only,
below) is a statement about a final, citable 18.0 list, not about a
moving draft. If a future 18.0 erratum changed `emoji-test.txt`, the
sha256 pin would catch it.

## Where indices change — what is already established

From the seat 161/162 record (corrected/pink board variant):

- 16.0 → 0/119 eligible matched; **17.0 → 124/124**; 18.0 → 0/122.
  The formula is not approximately version-robust; it is exact at
  17.0 and destroyed on both sides. That is the signature of
  insertions/deletions *before* board symbols in CLDR order shifting
  their indices: a shift of even 1 breaks `2047 − bitrev11` for
  essentially every pair, so matched-count is a cliff detector, not a
  distance measure. The differential counts from `track2.c`
  (changed/unchanged vs 17.0, delta range, per-position list) are the
  actual distance measure and are the new output of this track.
- Board glyphs absent from older lists are already known in part:
  seat 061 found 251/256 sequences in Emoji 15.1, with post-15.1 rows
  9, 52, 196 (ballet dancer), 232 (distorted face), 244. Those rows
  must appear in `missing_positions` for 13.1–15.1 (and 16.0 if the
  glyph is 17.0-new); the instrument prints the full missing list per
  version so this is checked, not assumed.
- The 2048 cut: at 17.0 all 248 regular tiles have index < 2048
  (max 2044) and the 8 exception objects sit at 3164–3559. In other
  versions some regular tiles cross the 2048 boundary or go missing,
  which is why eligible counts differ per version (119 at 16.0,
  122 at 18.0 in the pink-variant record). Eligible-count movement is
  itself differential information and is printed per version.

## Instrument output (CI)

`experiments/167-finalization/track2.c`, args
`transcription.csv 13.1=<path> 14.0=<path> ... 18.0=<path>`
(all seven; 17.0 required as reference). Per version, one JSON line:

- `fq` list size, `file_version` header, `present`/`missing` of 256,
  `missing_positions`;
- mirror `matched`/`eligible` under the frozen rule;
- `vs17`: `changed`, `unchanged`, `missing_in_version`,
  `missing_in_17`, `delta_min`, `delta_max`, `abs_delta_sum`;
- `changed_positions`: every board position whose index differs from
  17.0, with arm, codepoints, `idx17`, `idx`, `delta` — this is the
  "where" of the differential, position by position.

Plus one `step` line per consecutive version pair
(index-changed / gained / lost counts), so the version at which each
shift enters is visible without diffing the vs-17 lists by hand.

Interpretation limits, frozen before the run:

- A changed index means the CLDR-order neighbourhood changed; it does
  not by itself say the author used that version. Only the 17.0
  exactness (123/124 red board, 124/124 pink prediction) pins the
  author's list.
- Delta magnitudes are insertion counts before the symbol, not
  semantic distances.
- This audit says nothing about nonce encoding. It finalizes the
  transcription/version substrate that any encoding claim must use.

No scalar, key, or WIF anywhere in this track.
