# Experiment #7 Track B — Data anomaly audit

Canonical board: 123/124 matched, pos189 red heart idx144,
pos67 woman cook idx951 blind-confirmed, Emoji 17.0 pinned
(fq CLDR order, 0-based, strip FE0F). No candidate generation.
Instrument: `trackb.c` (CI-only) re-measures distinct indices,
max regular idx, min exception idx, distinct orbits, matched.

Three-question gate per proposal: (1) visible in first post?
(2) independent reviewer finds same? (3) falsifiable math
prediction? Clue mortality: falsified = dead registry.

---

HYPOTHESIS: B1 — Mirror relation is the "obvious weird thing".
SOURCE: First-post image; huanca2 #136; seats 161/162/167.
OBSERVATION: idx(partner)=2047-bitrev11(idx), 123/124 canonical,
122/124 independent core, chance ~10^-404.
WHY_UNUSUAL: Exact algebraic relation across 124 pairs in
Unicode-list index space; not a design choice.
MATHEMATICAL_INTERPRETATION: Board generated from 124 free
11-bit values; partner deterministic.
PREDICTION: Independent transcription + Emoji 17.0 list
reproduces 123/124 with sole mismatch 67/189.
FALSIFICATION_CRITERION: Independent re-transcription breaks
>1 further pair, or another list version matches equally.
INDEPENDENT_REVIEW: Two transcriptions, C + Lean implementations,
version cliff 16.0/18.0 = 0 matched.
VERDICT: PROVEN data anomaly. Gate: Q1 FAIL as *visible* —
needs transcription+list, not eyeball-obvious; Q2/Q3 pass.
So it is the board's structure, probably not what author
called "obvious" in the picture. Observation, not encoding.

HYPOTHESIS: B2 — Exception population is deliberately disjoint.
SOURCE: Seats 161/162; canonical transcription.
OBSERVATION: 8 object glyphs idx 3164-3559, all arm B, exactly
4 complete within-arm pairs (p~2.6e-8 random); no tile in
[2045,3163]; regular max idx 2044, all 248 distinct.
WHY_UNUSUAL: Gap of 1119 empty indices between populations;
placement cannot be random.
MATHEMATICAL_INTERPRETATION: Exceptions are a separate layer
(legend/markers), excluded from 11-bit mirror by construction.
PREDICTION: trackb.c prints max_regular=2044,
min_exception=3164, distinct_indices=256.
FALSIFICATION_CRITERION: Any canonical tile in gap, or
exception joining mirror under shared transform (exhaustively
0 hits seat162 — already tested).
INDEPENDENT_REVIEW: Seat162 unicode+geometry+adversarial roles.
VERDICT: PROVEN anomaly, role unknown. Gate Q1 partial
(objects visible, disjointness not), Q2/Q3 pass. Does not
justify coefficient/modulus/encoding. Clue stays alive only
as "separate layer", mortality: if a shared transform is
ever found, separate-layer reading dies.

HYPOTHESIS: B3 — Without-replacement orbit sampling.
SOURCE: Seat162 information analysis.
OBSERVATION: All 124 orbits distinct, all 248 regular indices
distinct; P(no orbit collision)~4.2e-4 under independent
uniform sampling.
WHY_UNUSUAL: Author sampled orbits without replacement —
permutation-style generation, not independent filler.
MATHEMATICAL_INTERPRETATION: Free data is an ordered sample
of 124 from 1024 orbits + orientation.
PREDICTION: trackb.c distinct_orbits=124.
FALSIFICATION_CRITERION: Duplicate orbit in canonical board.
INDEPENDENT_REVIEW: Seat162 + seat164 redundancy (BM 682/1364
random, no generator signal).
VERDICT: PROVEN generation property. Gate Q1 fail (invisible),
Q2/Q3 pass. Permutation/rank encoding families already dead
(Exp3); this property alone revives nothing.

HYPOTHESIS: B4 — Single off-by-one pair is author-side exception.
SOURCE: Seats 163/166/167/168.
OBSERVATION: Pair 67/189 fails by exactly 1 (951 -> predicted
145 pink, observed 144 red); pos67 blind-confirmed woman cook
90%/95%, pos189 grey median 90 = RED by frozen rule.
WHY_UNUSUAL: One adjacent-index failure in an otherwise exact
123-pair structure.
MATHEMATICAL_INTERPRETATION: Author placed red where formula
wants pink (error or deliberate marker); derivation, if any,
cannot depend brittlely on this tile.
PREDICTION: No other pair fails under canonical reading.
FALSIFICATION_CRITERION: Blind re-check overturns pos67 or
pos189 reading.
INDEPENDENT_REVIEW: Blind reviewers both tiles, synthetic
grey bands, radius-stable median.
VERDICT: SUPPORTED. Gate Q1 fail, Q2/Q3 pass. 124/124 claim
dead permanently (clue mortality applied).

HYPOTHESIS: B5 — Emoji 17.0 pinning is itself the clue.
SOURCE: Seat161 version sweep, seat167 differential.
OBSERVATION: 16.0 -> 0/119, 17.0 -> exact, 18.0 -> 0/122;
17.0->18.0 changes 255 board indices.
WHY_UNUSUAL: Board is exact only in one list version.
MATHEMATICAL_INTERPRETATION: Author generated board against
Emoji 17.0 fq list (current at creation); coordinate system,
not necessarily a planted clue.
PREDICTION: Any other version gives ~0 matched pairs.
FALSIFICATION_CRITERION: Another version/version-independent
ordering reproduces relation.
INDEPENDENT_REVIEW: Seat167 differential audit, sha256-pinned
files, 18.0 released-list status documented.
VERDICT: PROVEN coordinate pin. Gate Q1 fail, Q2/Q3 pass.
"17" separator coincidence remains post-hoc, not evidence.

HYPOTHESIS: B6 — Exception k-set {18,23,44,47} encodes data.
SOURCE: Seat162 geometry.
OBSERVATION: Gaps 5/21/3, no Klein-4 closure, no shared
transform, k values ordinary.
WHY_UNUSUAL: Placement deliberate (B2) but positions show
no algebraic pattern.
MATHEMATICAL_INTERPRETATION: None justified.
PREDICTION: None falsifiable without inventing rule post-hoc.
FALSIFICATION_CRITERION: Already fails gate Q3.
INDEPENDENT_REVIEW: Seat162 geometry/adversarial.
VERDICT: DEAD as encoding clue (mortality). Observation only:
deliberate placement, ~19.3 bits capacity if uniform.

---

## Track B verdict

Data anomalies proven: mirror structure, disjoint exceptions,
without-replacement orbits, single off-by-one, 17.0 pin.
None is eyeball-visible in the first post, so none cleanly
matches "obvious weird thing in the picture" — that referent
is more likely visual (Track A) or post-level (Track C).
No data anomaly currently yields a falsifiable nonce
prediction; no new candidate family justified from Track B.
