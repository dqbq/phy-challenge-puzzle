# Experiment #2 — Adversarial / counterexample review of the 124/124 claim

Role: attack the interpretation, not confirm it. Data: seat 161
`result.json` (CI 52455071666), corrected transcription, Unicode
Emoji 17.0 `emoji-test.txt` (sha256 `1d8a944f…acda`, re-fetched and
re-parsed with awk for this review; 16.0/18.0 likewise). No Python,
no scalar/key material.

## Verdict up front

The structural claim survives every attack below except one
qualification: **the honest evidential core is 122/124, not
124/124**, because the last 2 matches were obtained by accepting
the formula's own predictions as transcription corrections. That
qualification does not rescue any alternative explanation — 122/124
is already astronomically beyond chance or search overfitting —
but reports should stop presenting 124/124 as 124 independent
confirmations. It is 122 confirmations + 2 predictions, one of
which (ninja tone) is independently plausible and one of which
(pink heart) still lacks independent visual verification.

## 1. Overfitting: 20,160 candidates + chosen corrections

### Chance probability

For a random board, a pair matches only if the partner tile is the
one specific index predicted out of the 2048-index domain:
p ≈ 1/2048 per pair. For 124 pairs:

- P(124/124) ≈ (1/2048)^124 ≈ **10^-411**
- P(122/124, the pre-correction result) ≈ **10^-404**

These assume uniform indices. Board tiles are not uniform over all
3944 fq entries — they are Smileys/People — so be generous: even
at p = 1/100 per pair (partner constrained to a 100-emoji plausible
set), P ≈ 10^-248. At an absurd p = 1/10, P ≈ 10^-124.

### Multiple comparisons

20,160 candidates were measured, and they are heavily correlated
(the top 10 are one configuration under three near-identical lists).
Bonferroni: multiply by 2×10^4 — irrelevant against 10^-248.
Even charging the whole community search history at 10^12 implicit
hypotheses (every formula/pairing/list anyone tried since June)
changes nothing. Overfitting via candidate selection is **dead** as
an explanation. The margin confirms it: the same configuration on
Emoji 16.0 gives 0/119 and on 18.0 gives 0/122 (re-measured here);
there is no near-miss continuum, only an exact hit at 17.0.

### The correction circularity (strongest objection)

Two matches were manufactured, in the narrow sense:

- pos 251 ninja: seat114 had default tone; formula predicted
  medium-light, which is what seat002 originally read. This
  correction is independently supported (two transcriptions
  disagreed; formula sided with one of them).
- pos 189 pink heart: **no transcription ever read pink heart.**
  Both read red heart. The tile was relabelled purely because the
  formula predicted idx 145. In a greyscale image red vs pink heart
  is genuinely hard to distinguish, so the correction is plausible
  — but plausibility is not verification. Until someone checks the
  tile's grey level against known red/pink heart renders, or an
  independent transcriber reads it blind, "124/124" contains one
  self-fulfilling match.

Quantitatively this costs almost nothing: an adversary allowed to
rewrite any 2 of 248 tiles gains at most 2 matches, and 122/124
pre-correction is already 10^-404 territory. But it matters for
honesty of presentation and for downstream work: **pos 189's
identity is currently formula-derived, so it cannot be used as
independent evidence for anything that assumes the formula**
(e.g. counting it as a confirmed free symbol in information
arguments is fine — its index is what the formula says — but
citing it as transcription truth is circular).

A second, softer circularity: seat114's 10 revisions came from
SecretAdmirere's list, independent of the formula — good. But the
decision to try seat114's variant at all, and to keep the
configuration that scored best, was post hoc. As shown above, the
numbers are far too extreme for this to matter.

## 2. Author-generated vs emergent from CLDR structure

Could CLDR ordering + tone structure make the relation emerge
without the author constructing the board from it? No mechanism
exists:

- CLDR index low bits encode local variants (tone blocks of 6,
  gender triples); high bits encode category. `2047 − bitrev11`
  maps a tile's low bits (its tone/variant) to the partner's high
  bits (its category) and vice versa. Emergence would require the
  spiral placement to couple tile A's skin tone to tile B's
  category across the arm — placement is geometric, CLDR order is
  taxonomic; nothing couples them except author construction.
- Measured index distribution is what author-generation predicts
  and emergence does not: all 256 indices distinct; regular indices
  spread across all eight 256-blocks (43/32/28/34/28/32/27/24);
  free-side (k<64) histogram likewise flat (15/16/15/21/11/18/12/16);
  mean free index 1010 vs uniform expectation 1023.5; per-bit
  one-counts 56–75 of 124 (mild, consistent with noise over
  11 bits). A board assembled by picking "nice" emojis would
  cluster; a board generated from 124 chosen 11-bit values and
  their computed partners looks exactly like this.
- 178/248 regular tiles carry a skin tone — a side effect of
  indices landing inside People & Body tone blocks, not a design
  choice anyone makes tile-by-tile.

Conclusion: author generated the board from the formula (or an
equivalent construction). The remaining question is only what the
124 free values encode, if anything.

## 3. Are the exceptions special, or a ≥2048 cutoff artifact?

Both, in a specific way: the cutoff is real (11-bit domain), but
the exceptions are not boundary cases.

- Exception indices (Emoji 17.0 fq): ❓3559, 🧮3281, 🔑3373,
  🔓3370, ⚠️3463, 🪙3315, 🧩3164, 💡3294. All ≥3164 — over a
  thousand past the boundary. **No tile on the board has index in
  [2045, 3163].** Two populations with a clean gap, not a continuum
  clipped at 2048.
- Regular tiles do approach the boundary as uniform sampling
  predicts: max regular index 2044; 7 tiles ≥2000 (expected 5.8);
  1 tile ≥2040 (expected 1.0); 18 ≥1900 (expected 17.9). So the
  regular population is uniform on [0,2048) and the exception
  population is disjoint from it.
- The 2048 boundary itself cuts mid-tone-block (idx 2048 = person
  mountain biking: dark skin tone; People & Body continues well
  past it; first 2048 fq entries = 170 Smileys + 1877 People + 1).
  So the domain is exactly 2^11 by construction, not a category
  boundary the author happened to respect.
- Placement is also non-random: all 8 objects in arm B
  (p ≈ 0.0035 if random) and forming exactly 4 complete within-arm
  pairs (p ≈ 2.6×10^-8 if positions random). The exceptions were
  placed as pairs, deliberately.

Version-shift sensitivity cuts the other way: the whole structure
exists only at Emoji 17.0 (16.0: 0/119, 18.0: 0/122). If the author
had used a list where objects fell below 2048, they'd have been
regular pairs. So "exceptional" is a property of (glyph category ×
17.0 list), and any theory of the exceptions must explain why the
author chose glyphs from Objects/Symbols/Activities — categories
whose 17.0 indices sit far outside the 11-bit domain — rather than
treating exceptionhood as intrinsic to the glyphs.

## 4. What would falsify "124 free symbols"?

The reading says: 124 independent 11-bit values (1364 bits of
capacity) + 4 exception pairs; everything else is determined.
Note it does **not** say 124 bits, and capacity ≫ 256-bit nonce,
so most of the capacity must be redundancy, decoy, or structure
not yet seen. Falsifiers / refinements to hunt:

1. **Constraint among free values.** Any exact relation across the
   124 (fixed sum/xor, Klein-4 square relations, bit planes
   determined by position, free values derivable from exception
   positions/identities) reduces the true free count. Current
   checks: sum 125280, xor 1478, bit counts near half — no trivial
   constraint, but only trivial ones were checked here.
2. **Exceptions join the formula under another transform.** If a
   second list/offset/transform makes the 4 object pairs satisfy
   an analogous relation, the board is 128 pairs and "exception"
   was a domain artifact of one list. (Huanca2 claimed to have
   checked offsets −64..+2048, 11/12-bit, complemented, constant
   sum — unverified by us; seat 161 did not retest exception
   transforms.)
3. **Free values are themselves derived.** If the 124 values are
   generated from a shorter seed (e.g. PRNG stream, s-bytes, H,
   geometry), "124 free symbols" is a description of the board,
   not of the information. The 4 ms claim suggests a short
   derivation exists.
4. **Nonce-encoding failure.** If every natural encoding of the
   124 values (bit planes, low bits, ordering variants) fails
   public-key verification while an encoding using exception
   data succeeds, the information lives in the exceptions and the
   124 are carrier/redundancy.
5. **Independent transcription contradiction.** A blind
   re-transcription (especially pos 189) disagreeing with the
   corrected board at a regular tile, with image evidence, would
   break 124/124 back to ≤123 and reopen whether the formula is
   exact or approximate-by-design.

## Strongest objections, ranked

1. **124/124 overstates independence**: evidential core is 122/124
   + 2 formula-predicted corrections, pink heart unverified
   independently. (Presentation/circularity issue, not a threat to
   the structure.)
2. **Capacity embarrassment**: 124×11 = 1364 bits for a 256-bit
   nonce. "124 free symbols" explains the board's redundancy but
   not yet where the information is; most capacity must be inert.
   Any information claim needs the encoding, not the count.
3. **Exception theory is list-relative**: exceptionhood depends on
   Emoji 17.0 indices; a theory must explain category choice, and
   exception-transform space (offsets/complements/other lists) has
   not been independently retested by us.
4. Overfitting, chance, and CLDR-emergence explanations are
   quantitatively dead (≤10^-124 under the most generous
   assumptions, ≤10^-404 realistically).
