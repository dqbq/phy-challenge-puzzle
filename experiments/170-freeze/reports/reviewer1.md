# Reproducibility Reviewer 1 — freeze audit

Scope honoured: only SNAPSHOT.md, CANONICAL-TRANSCRIPTION.md,
PUZZLE.md read. No candidate search, no Python, no commit.

## 1. Canonical board internal consistency

Consistent core across snapshot + canonical doc:
- Formula `idx(partner)=2047-bitrev11(idx)`, Emoji 17.0 fq
  CLDR 0-based strip-FE0F, within-arm pairing, 124 eligible
  + 4 exception pairs = 128. Arithmetic closes.
- Sole mismatch 67/189: idx 951 vs red 144, predicted 145,
  off by exactly 1; reverse prediction 1975. Consistent.
- Exceptions: 8 glyphs, indices 3164-3559, all arm B,
  gap [2045,3163]; max regular 2044 implied. Consistent.
- 124 distinct orbits, 256 distinct indices: compatible
  with 124 pairs + 8 exceptions (248+8=256).

Staleness / tension found (not contradictions of fact,
but of document state):
1. Canonical doc says 123/124 is *expected, pending CI*
   and pos67 blind check *owed*; snapshot records both
   done (CI 167 green listed; pos67 blind 90/95%).
   Snapshot supersedes; canonical doc should be amended
   or annotated, else a fresh reviewer cites 122/124 +
   "owed" and understates the freeze state.
2. PUZZLE.md is materially stale vs snapshot: byte layout
   "open experiment" vs exact z proven; "9 significant
   bytes are data / centre of puzzle" vs s-byte selector
   dead; community transcription "to be validated" vs
   canonical board. PUZZLE.md must not be used as current
   evidence without the snapshot overlay.
3. Snapshot "Proven" includes pos189 RED + pos67 blind;
   canonical doc correctly limits RED to grey-vs-pink
   incompatibility, not author intent. Snapshot wording
   is acceptable only with that limit attached.
4. Independent core 122/124 vs canonical 123/124: both
   stated, distinction preserved. Good; 124/124 retired
   in both. No internal claim of 124/124 canonical.

Verdict: canonical claim internally consistent, modulo
document staleness in (1) and (2).

## 2. Dead registry completeness vs snapshot

Cannot be verified complete from the three permitted
files alone — no per-family rejection criteria, family
sizes, or attempt counts are in the snapshot (only CI
run ids for Exp3/4/5/167/7). Within-document checks:
- Dead list covers every family the snapshot's own
  narrative implies was tested (direct, permutation/rank,
  orientation/mixed, PRNG, combined F1/F2/F3/F5, R2, R3,
  s-selector, 1-bit, Klein-4, exception k-set, PGP).
- PUZZLE.md live claims that snapshot kills: s-bytes-as-
  data (selector dead), PGP hint as first-post clue
  (dead), Kangaroo (author-rejected in PUZZLE.md but
  absent from snapshot dead list — add it, with reason
  "author rejection", distinct from tested-and-failed).
- Gap: "combined F4" (aggregates) not named; F1/F2/F3/F5
  named implies an F4 existed. Registry should name it
  or state no F4.
- Each dead entry needs its rejection criterion + count
  in the registry itself for the freeze to be auditable
  without trusting CI logs.

Verdict: plausible, not auditable-complete as frozen.

## 3. Three-question gate on open items

Gate: Q1 visible in first post? Q2 independently
findable? Q3 falsifiable prediction?

| Open item | Q1 | Q2 | Q3 | Verdict |
|---|---|---|---|---|
| k planted | No (inference) | No | None stated | Open, observation |
| board verifier/carrier/filler | Board yes, role no | Role no | None without named F | Open |
| obvious weird thing | Claimed in picture | Not identified | None | Open |
| coin role | Yes | Yes (only colour) | None stated | Observation |
| separator role | Yes (17 '=') | Yes | None (17=Emoji17 post-hoc) | Observation |
| headline role | Yes | Yes | None | Observation |
| nonce encoding | No | No | None | Open |
| switchboard | No (not first post) | Human gate | None here | Open, external |

No open item passes all three. Correctly classified Open,
none promoted. Coin/separator/headline pass Q1+Q2 only.

## 4. New relation

None proposed. Any future relation must first write:
source observation, exact mathematical prediction,
family size F, rejection criterion, negative control —
before any test. That is the falsification-first rule;
no relation in the three files meets it today.

## Summary

Freeze is sound in substance: consistent canonical board,
honest Open classification, dead families named. Fixes
owed: annotate canonical doc (123/124 measured, pos67
done), mark PUZZLE.md stale, add Kangaroo + F4 to dead
registry with criteria/counts per family.
