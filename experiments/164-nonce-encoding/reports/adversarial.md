# Experiment #3 — Adversarial review of the nonce-encoding premise

Date: 2026-12-29. No Python, no commit, no key/WIF. Inputs: seats
161/162/163 (122/124 independent; pink heart unverified, grey
favours red; capacity ≈1352 bits; exceptions deliberate;
signature bridge negative).

## 1. The premise under attack

"124 regular symbols encode the 256-bit nonce; search encodings
until one validates." Three hidden assumptions:

1. The nonce (or d) is in the regular pairs at all.
2. The encoding is in the family space we search.
3. A found pattern is evidence before oracle validation.

All three can fail independently. Capacity (1352 bits) proves
only that the board *could* hold it — a checksum board, a
seed-expanded board, and a nonce board have identical capacity.

## 2. Overfitting arithmetic

The oracle is a 256-bit filter: a random candidate hits with
p ≈ 2^-256. Even 10^12 tested candidates give expected false
hits ≈ 10^-65. So a HIT is never a coincidence — that part is
safe. The overfitting risk is the opposite direction: **pattern
mining without a hit**. Any statistic computed on 124 indices
(bit frequencies, residues, correlations with s/H/exceptions)
will produce "interesting" values at rate set by how many
statistics we try. With 6 tracks × dozens of transforms ×
parameter grids, the effective family is easily 10^6–10^9
implicit hypotheses; a p=10^-6 pattern is then expected, not
evidence. Seat 162 already saw this shape (bit1 +2.3σ, s-byte
coincidences at chance level).

Family-size accounting the search must publish per hypothesis:
- H1 direct 11-bit: orderings (draw/arm/sorted/rank: ~10) ×
  bit selections (which 256 of 1364 bits: if chosen post-hoc,
  C(1364,256) ≈ 2^900 — meaningless) × endianness/reversal.
  Only pre-registered bit selections count.
- H2 permutation: 124! ≈ 2^688 orderings; any "rank of sorted
  orbits" extraction must fix the ranking rule before seeing
  output, else the family swallows the target.
- H4 orientation: 124 bits — already dead alone (seat 162:
  124 + max exceptions 114 < 256); orientation can only be a
  component, and adding it multiplies family size by its
  combination choices.
- H5 mixed: product of the above. Mixed hypotheses are where
  overfitting lives; each added component must be justified
  before testing, not after a near-miss.

Rule that keeps this honest (user's own): specification first,
test second, family size stated, oracle HIT is the only
positive evidence. Near-misses, partial byte matches, and
"structured-looking" outputs are null results.

## 3. What distinguishes true encoding from coincidence

Only: candidate k with x(k·G)=r (z-free) or d with d·G=Q,
reproduced by an independent implementation from the image
alone, no manual corrections, no arbitrary parameters. Anything
short of that — however pretty — is indistinguishable from the
10^6-hypothesis noise floor. Conversely, a HIT needs no
statistical defence: p≈2^-256 per candidate makes family size
irrelevant unless the family approaches 2^200, which no
feasible search does.

## 4. Alternative: board as redundancy/checksum

Serious alternative the premise ignores: the mirror structure
may be **error-correction / integrity**, not payload. Evidence
for: 124 pairs are fully redundant (partner determined);
distinct orbits = sampling without replacement, exactly what a
generated checksum/permutation board looks like; exceptions are
thematic markers (❓🔑⚠️🧩💡🪙🔓🧮 reads as a legend, not data);
signature bridge negative; s is constructed backwards with
71 significant bits — the author demonstrably hid structure in
the signature, not only the image. Under this reading the nonce
derives from message/signature/exceptions (e.g. s-bytes select,
exceptions order, board verifies), and regular-pair encoding
search is searching the checksum. The 4 ms claim fits: checksum
verification + short derivation is milliseconds; so is direct
extraction. 4 ms discriminates against search/grinding, not
between these two.

Implication: Experiment #3 should budget a track for
"nonce elsewhere, board = verifier" with the same rigour, or
state explicitly why it's excluded. Author hints ("no hashing",
"no loose ends", skills = modular arithmetic + curve + basic CS)
fit a short algebraic derivation better than a 1364→256 bit
selection puzzle, which would be an arbitrary-parameter design
— exactly what the acceptance criteria forbid.

## 5. Pos 189 if red: the idx-by-1 failure

Seat 163: pos189 median grey 90 vs black heart ref 21, mending
101, growing 109, ribbon 130 — plain heart, darker than refs;
grey favours red (❤️ idx144) over pink (🩷 idx145, lighter
colour). If red, pair 67/189 fails by exactly 1 index
(predicted 145, observed 144). Alternatives:

a) **Pos 67 misread.** Predicted partner of red heart is
   person swimming: medium-dark (from seat 161 mismatch
   report). Transcription pos67: woman cook medium-dark,
   confidence high, neighbours pos65 man astronaut, pos68 man
   teacher, pos69 victory hand — no repo data contradicts it;
   cook (chef hat + pan) vs swimming (arms/water) are visually
   distinct even in grey. Weak alternative, but only a crop
   check kills it; do the same blind crop for pos 67.
b) **List shift.** A one-entry insertion before idx145 in the
   author's list (different 17.0 draft?) would shift hearts but
   also everything after — 122 other pairs would break. Dead,
   unless insertion is between 144 and 951 and a compensating
   deletion before 951... contrived, no evidence.
c) **Author error.** One tile wrong in generation (red placed
   where pink computed — adjacent in list, similar glyph).
   Plausible precisely because idx differ by 1 and glyphs are
   near-identical; author may never have noticed. Then
   transcription truth = red, formula = design intent, and
   encoding extraction must use predicted 145 or tolerate the
   error — a manual correction, violating criterion 3 unless
   the derivation itself is error-tolerant (checksum reading
   predicts exactly this tolerance!).
d) **5th exception.** Pair 67/189 is a deliberate near-miss
   marker. But exceptions are object glyphs in arm B; this is
   arm A people/symbol. No thematic fit. Weakest.
e) **Pink heart, grey misleading.** Rendering/grey conversion
   could darken pink; seat 163 refs are different heart types,
   no pink-heart reference tile exists on board. Not excluded —
   grey favours red, does not prove red.

Note (c)+(checksum): if author erred by one adjacent glyph and
the puzzle still solves in 4 ms, the derivation cannot depend
sensitively on that tile's exact index — evidence against
direct-index H1 in its brittle form, for redundancy-tolerant
readings. This is testable only via a HIT, but it should lower
H1's prior until pos189/67 crops resolve.

## 6. Recommendations

1. Pre-register each hypothesis + family size before testing;
   publish null counts.
2. Add "board = checksum, nonce elsewhere" as an explicit
   competing track.
3. Blind crop pos 67 alongside pos 189; get a pink-heart grey
   reference from the same emoji font if identifiable.
4. Treat any non-HIT pattern as null regardless of beauty.
5. Prefer encodings an author implements in <4 ms with basic
   CS + modular arithmetic; penalise arbitrary bit selections.
