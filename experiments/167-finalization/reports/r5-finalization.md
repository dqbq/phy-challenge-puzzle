# Seat 167 Track 1 — R5 finalization report

Task: confirm pos189 RED from repo evidence, pos67 check
plan/execution from repo data, canonical transcription
revision. Deliverables: `../CANONICAL-TRANSCRIPTION.md`,
`../track1.c`. No commit, no local C run, no Python,
seat002 CSV untouched, no key/WIF.

## Evidence chain for RED (all pre-existing, re-audited)

- Seat 163: blind crop + split reviewers (pink 65 / red 75)
  + grey median 90 vs red-based refs 101/109/130, black 21
  (CI 52456510591). Then: unresolved, favours red.
- Seat 166 R5: frozen synthetic-band rule (<135 RED,
  >155 PINK), CI 52458375067 GREEN, median 90, radius-stable
  90/90/87, p75 103 below pink floor. Verdict RED.
- Both transcriptions independently read red heart; pink
  (idx 145) was purely the formula prediction (seat 162).
- Conclusion: canonical pos189 = red heart `2764 FE0F`,
  idx 144. Residual caveats: author intent / nonstandard
  pipeline not excluded; RED says nothing about nonce
  encoding. This resolves a transcription ambiguity, not
  the cryptographic problem.

## Count reconciliation (important)

122/124 = independent evidential core (seat114 variant,
pre-correction; failures 5/251 and 67/189). Canonical
revision additionally applies the independently supported
ninja medium-light correction at pos251, so its measured
count is expected to be **123/124 with sole mismatch
67/189 (predicted 145, observed 144, off by 1)**.
`track1.c` verifies joined=256, eligible=124,
exception_pairs=4 and prints the mismatch list; parent must
run it in CI before 123/124 is cited as measured. 124/124
belongs only to the pink-forced variant and is retired as
a transcription claim.

## Pos67: plan, not executed

Execution needs image cropping + blind reviewers, which is
parent/human-gate work, not repo-data work; not faked here.
Frozen plan (seat166 R5 §4): locate centre, 160×160 crop +
neighbour controls, two blind reviewers, forced choice incl.
woman cook vs person swimming, both ≥70% to confirm.
Repo data today: pos67 woman cook medium-dark, high
confidence, idx 951; predicted partner of red heart is
person swimming medium-dark idx 1975 — visually distinct
glyphs, so misread is unlikely but unproven. Until executed,
pair 67/189 alternatives (pos67 misread / author adjacent-
glyph error / darkened pink) all stay open.

## Instrument

`track1.c`: loads seat002 CSV, applies canonical diffs in
memory (seat114 table minus pos251, pos189 red and pos251
ninja explicit), loads Emoji 17.0 fq list from `17.0=` arg,
strip-FE0F indices, within-arm mirror count, JSON counts +
mismatch list only. Bounds-checked copies
(`-Wall -Werror=format-truncation` clean by construction;
CI decides). Exit 0 iff joined/eligible/exceptions match
canonical expectation; matched count is reported, not
asserted, so a surprising count cannot silently pass.
