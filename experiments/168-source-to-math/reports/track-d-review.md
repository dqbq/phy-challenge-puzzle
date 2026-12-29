# Experiment #6 Track D — Independent adversarial + math review

Seat 168, Track D. Written **without reading any other seat-168
report** (independence requirement). No candidate search was run.
No Python. Nothing committed by this track. No key/WIF/scalar
appears in this document.

Scope: audit the *reasoning* that turns first-post clues into
mathematical relations — confirmation-bias risks, accidental-match
rates, missing assumptions — and state what would count as an
independently justified clue → relation step, plus a pass-criteria
audit for Experiment #6 as specified by the owner (2026-12-29).

Established inputs used (all pre-seat-168, CI-verified or measured):
mirror formula `idx(partner) = 2047 − bitrev11(idx(tile))` under
Emoji 17.0 fully-qualified CLDR order, 0-based, strip FE0F,
within-arm pairing; 122/124 pairs independently supported,
124/124 only with the formula-predicted pink heart at pos 189;
pos 189 grey median 90 → RED under the frozen seat-166 rule
(red band ≈63–133, pink ≈166–212, Rec.601); 4 exception pairs,
all arm B, indices ≥2048, no shared transformation found;
capacity ≈1352.8 bits (distinct orbits + orientation), 124 orbits
all distinct; Experiment #3 families (direct index,
permutation/rank, orientation/mixed, simple PRNG/LCG/LFSR) dead;
Experiment #4 combined-artifact family dead, negative control
clean; Experiment #5 R2 (1221 source-labelled coefficients) and
R3 (38 CRT variants) dead, controls clean; Oracle V2 gate passed
(tri-state, range, strict hex, `x(kG) mod n == r`, KATs,
ASan/UBSan); exact signed text / `z` recovered (seat 116);
`s` = 23 zero bytes + 71-bit value; author statements: everything
in the first post, "no loose ends, no hashing", ~70%, "obvious
weird thing in the picture", <5 ms, skills = modular arithmetic /
Bitcoin's curve / basic computer science.

---

## 1. The central failure mode this track exists to catch

Every dead family so far died the same way: a *plausible* reading
was enumerated, tested, and missed. That is healthy. The unhealthy
version — the one Experiment #6 must not become — is:

1. notice a number/pattern in the first post (17 `=`, date digits,
   coin, exception glyphs, 256/128/124/64/11…);
2. assign it a mathematical role *because a role is needed*
   (coefficient, modulus, selector, seed, count);
3. test the resulting family;
4. on miss, keep the clue and change the role.

Step 4 is confirmation bias in procedural form: the clue is never
at risk, only its current interpretation is. A clue that survives
every failed interpretation is not evidence; it is a Rorschach
surface. With ~10 salient numbers in the first post and ~10
mathematical roles a number can play, there are ~100 clue→role
assignments before any structure is chosen, and each assignment
then has sub-variants (sign, order, arm, endpoint, pos-189 reading,
byte/bit order…). Experiment #5 already demonstrated the honest
version of this: R4 found **no STRONG coefficient or modulus**,
R2/R3 ran as labelled finite families, and both died. The correct
update from that is not "the coefficients were wrong"; it is
"number-spotting in the first post has so far produced zero
predictive relations, so the prior on the next spotted number
being load-bearing should go *down*, not stay flat."

**Rule D1 (clue mortality).** Every clue→relation proposal must
state, in advance, what result kills the *clue's relevance*, not
just the current family. If no imaginable result would retire the
clue, the proposal is not a hypothesis and must not consume a
search.

## 2. Accidental-match arithmetic (why "interesting" is cheap)

Three different match types are routinely conflated. They have
wildly different evidential values:

| Match type | Null probability per trial | Trials so far (order) | Verdict value |
|---|---|---|---|
| Oracle HIT (`x(kG)=r` or `dG=Q`) | ≈2⁻²⁵⁵ / 2⁻²⁵⁶ | ~10³–10⁴ candidates total across Exp #3–#5 | Conclusive. Family size irrelevant. |
| Structural exact match (e.g. 124/124 mirror) | ≈(1/2048)¹²⁴ ≈ 10⁻⁴¹¹ for the full board; 122/124 ≈ 10⁻⁴⁰⁴ | ~2×10⁴ enumerated configs (seat 161), ≤10¹² implicit | Conclusive as structure. This is the one real discovery. |
| Pattern/partial match (residue hits, bit-count deviations, small factors, sum/xor coincidences, 1–2 CRT residue matches) | 10⁻¹–10⁻⁶ depending on statistic | 10⁶–10⁹ implicit hypotheses across tracks, grids, orderings, readings | Expected noise unless p < 0.01/F with F = full implicit family, pre-registered. |

Consequences:

- **A HIT needs no justification; a pattern needs enormous
  justification.** Source-grounding matters for deciding *where to
  look* and for believing *patterns*, never for believing a HIT.
  Any review that demands clue-justification before accepting an
  oracle HIT has the logic backwards; any review that accepts a
  pattern because the clue "feels intended" also has it backwards.
- The mirror formula is not in the same epistemic class as
  anything found since. 122/124 cannot be a coincidence under any
  sane null, and no subsequent statistic (orbit bit counts
  47–67 vs expected 62, T1/T2/T3 measurements, exception-marker
  formulas 0/4, CRT residue matches 0–2 vs expected ≈0.2) is
  within a hundred orders of magnitude of it. Reports must not
  present these side by side as comparable "signals".
- Partial-match reporting is where bias enters: seat-166 R3
  variants with 2 residue matches (expected 0.207) look like
  "10× expected" until the 38-variant family and the 53–102
  inconsistencies in the same rows are read. **Rule D2:** every
  reported partial match must carry, in the same sentence, its
  expected count under the null, the family size F, and the
  corrected threshold. A match reported without those three
  numbers is marketing, not measurement.
- Post-hoc subset selection is the largest hidden multiplier:
  choosing 256 bits from 1364 is C(1364,256) ≈ 2⁹⁰⁰ possibilities;
  choosing which pairs/arms/endpoints/orderings "count" after
  seeing results multiplies F by similar factors. Any derivation
  whose selection rule was written after the output was seen is
  void, however clean the final formula looks. Spec-in-git before
  code runs (timestamp = registration) is the only enforcement
  that has worked; keep it.

## 3. Missing assumptions inventory

Assumptions currently load-bearing in source-to-math reasoning,
none of them proven. Each needs an explicit owner and a stated
falsifier, or it will silently steer Experiment #6.

1. **"k planted, d derived."** Working hypothesis only. The
   construction-order argument (choose k, choose small s, derive
   d) is the *only* feasible order producing small s cheaply, but
   "feasible" ≠ "used": the author could have ground for small s
   by search over messages/keys (expensive but not impossible),
   or chosen d first and k by a method we have not modelled.
   Symmetric reporting is mandatory: every k-side family that
   dies is also (weak) evidence about d-side structure, and
   vice versa. Do not let the hypothesis decide which misses
   "count".
2. **Small s ⇒ structured k.** Small s constrains only the ratio
   `(z + rd)/k ≡ s (mod n)`, `s < 2⁷¹`. It implies nothing about
   k's bit-length, entropy, or representability. Any argument of
   the form "s is small/simple, therefore k is recoverable from
   simple objects" is invalid without the missing middle step.
3. **Board = carrier vs verifier vs filler.** All three models
   predict the mirror constraint and the thematic exceptions.
   Redundancy statistics cannot separate a whitened checksum from
   sampled filler (seat-165 Track A identifiability point, still
   standing). "Checksum" without a named function F and a named
   external secret is unfalsifiable and must not be used as an
   explanation for Exp #3–#5 zero hits — zero hits are evidence
   against those families, not positive evidence for checksum.
4. **Emoji 17.0 is the author's list.** The version cliff
   (16.0 → 0/119, 17.0 → 124/124, 18.0 → 0/122) proves the board
   is *consistent* with 17.0 indexing; it does not prove the
   author used emoji-test.txt, CLDR order, or any list at all.
   An author generating 124 values in [0,2048) and rendering
   fq[value] from *some* toolchain produces the same board. The
   list is our coordinate system; treating its artefacts (group
   boundaries, the 2048 cut falling inside People & Body,
   exception indices ≥2048) as authorial intent is an assumption.
   In particular "exceptions are outside the index space" may be
   a fact about our coordinates, not about the puzzle.
5. **Transcription = ground truth.** 122/124 independent, pos 189
   RED by grey-band rule (synthetic calibration, author's exact
   desaturation pipeline unknown — nuisance parameter, bands
   separate under all tested conversions, but "RED supported"
   ≠ "author placed red heart": author error and nonstandard
   pipeline remain live), pos 67 not yet blind-verified. Any
   family whose result flips on pos 67/189 must report both
   readings; a family tested only on the pink reading is testing
   a board that probably does not exist.
6. **"Obvious weird thing" = a specific element.** Unidentified.
   Coin, separator, headline, exceptions, and the mirror
   structure itself are all candidates; the mirror structure is
   arguably the weirdest thing in the picture and may already be
   it. Assigning the quote to whichever element a track is
   currently studying is bias. The quote is evidence that
   *something* is intended, with zero discriminating power among
   candidates until one candidate makes a prediction the others
   don't.
7. **<5 ms ⇒ simple derivation.** 4–5 ms bounds total work, not
   conceptual simplicity: a few modular exponentiations, one CRT
   reconstruction, or one table lookup all fit; so does "the
   solver who knows the trick types one command". It excludes
   search, not structure. It must not be used to prefer
   algebraically-simple families over, e.g., representation
   tricks (byte order, point compression, recid/header handling)
   that are also fast.
8. **"No hashing" as constraint.** Author statement, treated as
   constraint not proof — correct as-is. Note z itself is a hash
   (Bitcoin message digest); "no hashing" presumably means no
   *additional* hash layer in the derivation. Families that
   quietly reintroduce hashing (seed expansion, hash-of-board)
   violate the stated constraint and need explicit justification
   to run at all.
9. **Author competence/craft uniformity.** The missing leading
   `J` in the original signature and the possible pos-189
   off-by-one both suggest the artefact contains at least one
   author-side imperfection. Derivations that require every
   element to be exact (brittle bit selection over all 124 pairs)
   carry a hidden assumption of perfection that the evidence
   already dents. Redundancy-tolerant readings deserve a prior
   bonus for this reason alone — stated as a prior, not smuggled
   in as a conclusion.

## 4. What counts as an independently justified clue → relation

A clue→relation step is independently justified only if **all**
of the following hold. This is the gate Experiment #6 proposals
must pass before any code runs:

1. **Source traceability.** The clue is quoted/located exactly
   (post number, byte/pixel coordinates, transcription position),
   and author statement vs community inference vs our measurement
   is labelled. "The coin looks important" fails; "coin is the
   only colour element, centre (x,y), author #132 mentions an
   obvious weird thing" passes as an observation (still not as
   a relation).
2. **Uniqueness of role.** The clue singles out *one* mathematical
   object/role, or the proposal enumerates the full set of roles
   it could play and counts them in F. If 17 could be a
   coefficient, a modulus, a count, a shift, or a version number,
   testing all five is F×5, and testing one chosen after seeing
   which "works" is void.
3. **Falsifiable prediction stated before test.** The relation
   predicts a measurable quantity (exact value, exact match
   count, distribution with stated null) and a rejection
   criterion, frozen in git before the test code runs. "We will
   look for structure" is not a prediction.
4. **Null model + family size published.** F includes implicit
   choices: orderings, endpoints, arms, signs, pos-189 reading,
   byte/bit orders, coefficient sets. Pattern claims require
   p < 0.01/F. Oracle-HIT claims require only the HIT plus
   independent re-derivation.
5. **Negative control in the same run.** Shuffled/mutant/
   perturbed-input control with expected-null outcome, plus a
   synthetic positive control proving the detector *can* detect
   the claimed structure (sensitivity) and does not label a
   known carrier/filler board as the claimed type (specificity).
   A detector never shown a true positive is uncalibrated.
6. **Independent reproducibility.** A second implementation (or
   second reviewer from the written spec alone, without seeing
   the first implementation's choices) reaches the same relation
   and the same verdict. If the spec cannot be re-derived by
   someone who hasn't seen the answer, it contains hidden
   post-hoc choices.
7. **Clue mortality clause (Rule D1).** The proposal states what
   outcome retires the clue itself. Families may die cheaply;
   clues must be able to die too.

Worked contrast: the mirror formula passes 1–7 retroactively
(exact source, unique relation, 122/124 vs null 10⁻⁴⁰⁴, controls
via version cliff and red-heart counterfactual, independently
reproduced in C and Lean). Every coefficient/modulus proposal to
date fails at step 2 (role not unique) — which is exactly what
R4 measured. Experiment #6's job is to find a proposal that
passes step 2, or to report honestly that none exists yet.
Reporting "no justified relation found" is a pass, not a failure,
if the audit was real.

## 5. Pass-criteria audit (owner's Experiment #6 criteria)

| # | Criterion | Audit verdict | What Track D requires as evidence |
|---|---|---|---|
| 1 | Every clue's original source traceable | **Achievable, mostly already true.** Separator/headline/coin/exceptions/mirror/signature all located in post #1 + author posts #132/#138/#140. | Per-clue source line with post number/date and author-vs-inference label. Any clue sourced only to community posts (#119 distance-11, #133 coin guesses, switchboard #123) must be flagged non-authorial. |
| 2 | ≥1 new hypothesis with specific mathematical prediction | **At risk — this is the hard one.** R4 already found no STRONG coefficient/modulus; a new prediction must come from a relation, not another number. | Prediction written before test, with the §4 gate checklist filled in. If no proposal passes §4, criterion 2 is honestly unmet and must be reported as such, not met by lowering the gate. |
| 3 | Prediction meets pre-set rejection criteria | **Procedurally sound if frozen.** | Rejection criterion + F + null in git before code; deviation = new family, new registration. |
| 4 | Independent reviewer reproduces interpretation | **This track is part of it; insufficient alone.** Track D reviewed reasoning without seeing other seat-168 reports, as required. Full criterion needs a reviewer re-deriving the *relation* from spec alone. | Named second implementation/re-derivation, disagreements reported, not averaged away. |
| 5 | No key/WIF/secret candidate in artifacts/logs/commits | **Standing law, currently honoured.** Oracle V2 + HIT-label-only outputs. | Grep-able absence: candidate scalars never printed, controls use public/synthetic values only, payout address never in repo. |

Overall: criteria 1, 3, 5 are procedural and on track. Criterion
4 is partially satisfied by construction (independent tracks).
Criterion 2 is the genuine research risk and the one most likely
to be faked by relabelling a number-spot as a "relation". Track
D's recommendation: **do not expand any search until a proposal
passes the §4 gate in writing.** If none passes, Experiment #6
closes as a source-to-math audit with a negative result on
justified relations — which is real progress, because it retires
the clue-recycling loop (§1) with evidence.

## 6. Specific bias traps for the remaining tracks

- **Track A (inventory):** completeness theatre — a long inventory
  feels like progress while adding no discriminating prediction.
  Every inventory row must end in either a §4-passing proposal or
  an explicit "no justified role" verdict. Rows ending in "could
  be significant" are unfinished.
- **Track B (k-planted falsification):** asymmetric falsification —
  designing tests that can kill carrier/verifier/external models
  but not the reviewer's preferred one. Each of the three
  questions needs a rejection criterion that its *proponent*
  would accept in advance.
- **Track C (pos 67/189):** upgrading 122/124 by assuming pos 67
  instead of blind-verifying it; or treating RED-at-189 as proof
  of author error rather than one of three live explanations
  (author error / pos-67 misread / nonstandard pipeline).
  Blind crop with frozen ≥70% both-agree rule (seat-166 plan)
  remains owed.
- **All tracks:** vocabulary drift — "signal", "structure",
  "evidence" used for pattern-class matches (§2, row 3) as if
  they were structure-class (row 2). Reserve "evidence" for
  corrected-significant results; everything else is "measurement".

## 7. Bottom line

The puzzle has yielded exactly one conclusive structural fact
(mirror, 122/124 independent) and a long, well-controlled list of
dead families. That combination is precisely where confirmation
bias does its damage: the one real fact makes the artefact feel
"close", and closeness licenses weaker standards for the next
pattern. Experiment #6 is correctly designed as an audit rather
than a search. Its success condition should be a *justified*
relation or an honest negative — not a hit, and not a pattern.
Zero hits to date retire families, not the puzzle; equally, zero
justified relations to date retire clue-recycling, not the clues'
existence. The next breakthrough, if it comes, will look like the
mirror formula did: exact, pre-registered or independently
reproducible, and impossible under the null — not like a residue
count of 2 against an expectation of 0.2.
