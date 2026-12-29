# Seat 161 — Mirror formula reproduction (huanca2 #136)

Status: **PENDING CI** (written 2026-12-29, not run locally per CI-only law).
First CI run 52453406443 was cancelled on user order (full 161-experiment
rerun is waste); CI is now selective — only changed experiments run,
C oracle (`tools/oracle.c`) for fast checks, Lean proofs (`lean/Oracle.lean`)
only when changed. Selective CI run 52454372020 RED at C oracle selftest
(BN_bn2hex uppercase vs lowercase constant); fixed in the next commit,
which also re-runs this seat and Lean under the selective rules.
Run 52454455271: C oracle GREEN, Lean RED (decide maxRecDepth);
maxRecDepth raised in the next commit, seat re-run again selectively.

## Claim under test

huanca2, Bitcointalk Phy Challenge #136 (2026-12-24): tiles transcribed
to emoji-list indices (two independent transcriptions agreeing 256/256);
board = 128 mirror pairs; for every regular pair
`idx(127-k) = 2047 - bitrev11(idx(k))`, holding 124/124; exceptions are
the 4 pairs carrying the 8 object glyphs ❓🔑⚠️🧩💡🪙🔓🧮; no renumbering
(offset −64..+2048, 11/12 bits, plain/complemented, constant pair sum)
brings the exceptions in. The post does **not** name the emoji list or
its Unicode version.

## Method (no hardcoded pass)

`run.c` in CI (C only; Python removed on user order 2026-12-29):

1. Integrity: image sha256 vs `data/puzzle.json`; transcription
   256 rows, arms 128/128, indices 1..256.
2. Second transcription: seat 114 diff table parsed via `ast`
   (never executed) → variant transcription; identical-row count
   computed. Huanca2's two transcriptions are unpublished, so their
   equality claim itself is untestable here.
3. Object pairs under within-arm pairing computed from the data.
4. Fetches `emoji-test.txt` for Unicode 13.1/14.0/15.0/15.1/16.0/
   17.0/18.0 from unicode.org, records sha256/bytes/header version
   (15.1 hash pinned from seat 061; others recorded first run,
   pinned in fix round).
5. Per version builds 10 candidate lists (fully-qualified all /
   smileys+people / people / no-tone variants / RGI / all-status /
   name-sorted / codepoint-sorted) and measures exact formula matches
   over 4 pairings (within-arm, A-B reversed, A-B same, draw reversed)
   × 4 normalizations (exact, strip tone, strip FE0F, strip both)
   × index base 0/1 × 3 formula variants × 2 transcriptions.
6. Writes `result.json` (machine-readable) and prints verdict:
   REPRODUCED only if some candidate reaches ≥124 exact matches;
   otherwise NOT_REPRODUCED with the best measured count.

## Acceptance criteria (user, 2026-12-29)

- 124/124 exact match under a pinned list/version.
- Each of the 4 exceptional pairs reported separately.
- Unicode-version sensitivity measured (all versions above).
- No hardcoded expected output.
- Image + transcription integrity verified.

## Limits

- Candidate space is emoji-test-derived lists only. A list from a
  specific library/font/keyboard ordering (Apple, Noto, emoji-mart,
  emojibase…) is not in this seat; a negative verdict refutes the
  claim for emoji-test-derived lists, not for every conceivable list.
- No scalar/key/WIF anywhere in this seat.
- ANALYSIS.md, seat 149 registry and Batch 16 architecture untouched.

CI selective/C-only conversion done 2026-12-29; this commit runs seat 161 (C) + Lean only.
