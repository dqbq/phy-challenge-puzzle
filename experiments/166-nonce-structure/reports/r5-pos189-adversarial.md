# Seat 166 R5 — pos189 independent verification + adversarial/reproducibility

Status: specification and decision rule frozen in this report
**before** `r5.c` runs in CI. No local C run. C only.
Honesty note: seat 163's median (90) is already known, so this
is not a fully blind test of the median; the new, genuinely
unseen measurements are the percentile profile, radius
sensitivity (r16/r32), and the synthetic-band table computed
by the instrument. The rule below is derived from synthetic
colour bands, not fitted to 90.

## 1. Question, stated without the formula

Tile pos189 is a plain heart. Two candidate identities:
red heart vs pink heart. No mirror formula, index, or partner
information is used anywhere in this track. Reviewers and
measurements see only the tile and reference hearts.

## 2. Synthetic-render model (frozen)

The board is a grey rendering of colour emoji; the exact
desaturation conversion the author used is unknown, so it is
treated as a nuisance parameter over the standard family:
Rec601 luma, Rec709 luma, channel average, HSL lightness.
(HSV value is excluded a priori: it maps both candidate
colours near white, incompatible with a medium-grey tile
under any identity.)

Candidate dominant-colour ranges (vendor red/pink hearts are
saturated red vs pale pink; ranges are deliberately wide):
- red:  R[200,255] G[0,80]   B[30,90]
- pink: R[240,255] G[130,190] B[160,210]

Predicted grey bands (instrument recomputes exactly):
- red:  approx 60–142 across the four conversions
- pink: approx 156–212 across the four conversions
The bands separate under every conversion in the family;
the conservative gap is roughly [142,156] worst-case and
[133,166] for Rec601.

Reference calibration already on the board (seat 163):
black heart median 21, red-based mending 101, growing 109,
ribbon 130 — all inside/near the red band, none near pink.
There is no known pink tile on the board; that absence is
exactly why the synthetic band, not a board reference,
carries the pink prediction.

## 3. Frozen decision rule

On the r=24 disc median grey `m` of pos189 (background >245
excluded, same protocol as seat 163):
- `m < 135`  → **RED**
- `m > 155`  → **PINK**
- otherwise  → **INCONCLUSIVE** (do not force a call)

Secondary consistency checks (reported, not decisive):
percentile profile shape vs reference hearts; median stable
across r=16/24/32 (a centre/edge artefact would move it);
p75 also below the pink band floor for a RED call to be
called "strong".

What this can and cannot prove: a RED verdict proves the
rendered tile's grey level is incompatible with a pale-pink
source under standard desaturation. It does not prove what
the author intended to place; author error remains a live
explanation, as does a nonstandard rendering pipeline
(e.g. author manually darkened tiles). A PINK verdict would
remove the seat-163 tension entirely.

## 4. Pos67 blind crop plan (owed, not executed here)

If pos189 = RED, the remaining transcription-side escape is
pos67 misread (transcribed woman cook, medium-dark). Plan:
1. Locate pos67 tile centre from the phyllotaxis geometry /
   visual grounding, as seat 163 did for hearts; crop
   160×160, scale 640×640. Crop neighbouring tiles too as
   unlabelled controls.
2. Two independent reviewers, crop only, no formula, no
   partner information, forced choice among a small set of
   person-role glyphs including woman cook and person
   swimming, plus "other/unsure", with confidence.
3. Frozen rule: pos67 identity is "confirmed as transcribed"
   only if both reviewers independently pick it at ≥70%;
   split or low confidence → identity stays open and both
   readings must be carried in downstream families.
4. Grey-profile comparison as secondary evidence only
   (skin-tone + clothing distribution), same instrument
   pattern as r5.c.
Until this runs, "122/124 independent" must not be upgraded
by assuming pos67.

## 5. Adversarial review of Exp5 R2/R3 (overfitting)

- **R2 coefficient justification is the whole game.**
  `R = aQ + bG` with free (a,b) is a restatement of
  `k = ad + b`; for any (a,b) there is a relation, so a
  search over arbitrary coefficients can only "succeed" by
  hitting the true (a,b), which is exactly as hard as
  finding k. Only coefficients with independent, source-
  grounded justification (clue numbers, exception positions,
  separator count, dates) are a test; everything else is
  brute force in algebraic clothing. Family size F must be
  published; a HIT is conclusive regardless of F (oracle
  filter ~2^-255), but any non-HIT "near relation" pattern
  with p ≳ 0.01/F is noise.
- **Sign ambiguity:** point equality must be reported as
  R = ±(aQ+bG) separately; x-coordinate-only matches double
  the family and must be counted as such.
- **R3 modulus shopping** is the CRT analogue: with enough
  moduli and residue rules, some residue pattern will look
  structured. Each modulus needs a source citation frozen
  before measurement, a null model (uniform residues),
  multiple-testing correction over all moduli × rules
  actually examined, and a negative control (same pipeline
  on a perturbed/public-random scalar must show no pattern).
  A residue coincidence is never key evidence; only a
  pre-registered residue prediction that reconstructs a
  candidate passing x(kG)=r counts.
- **"k planted, d derived" is a hypothesis.** R2/R3 results
  must be reported symmetrically: a null R2 family does not
  confirm d-side structure, and d must not be called noise.
- **Post-hoc rule ban:** any coefficient/modulus suggested
  by looking at Exp5 output is a new family requiring a new
  frozen spec, not a continuation of this one.

## 6. Reproducibility audit checklist (Exp5 gate)

- [ ] Spec (hypothesis, family, F, null model, stopping
      rule) committed to git **before** the code that tests
      it runs; commit hash = registration timestamp.
- [ ] C+Lean only; CI selective step runs only changed
      experiment; `-Wall -Werror=format-truncation` clean.
- [ ] Oracle V2 gate green in same repo state (tri-state,
      range/hex validation, x mod n, KATs, ASan/UBSan).
- [ ] Negative controls in the same CI job (perturbed
      input / wrong target / shuffled labels → 0 hits).
- [ ] Both pos189 readings declared per family, or RED/PINK
      verdict from §3 cited with its limits.
- [ ] Candidate scalars never printed/committed; HIT +
      family label only; discovery and verification separate
      stages (x(kG)=r, then dG=Q_published, independent
      re-derivation before any payout).
- [ ] Null counts published with the same prominence as
      hits; dead families named, not renamed-and-rerun.
- [ ] Result JSON/log extracted and committed with FINDINGS;
      CI run id recorded; verdict reported pass or fail.
