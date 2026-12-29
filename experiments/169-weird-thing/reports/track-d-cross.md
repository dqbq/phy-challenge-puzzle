# Experiment #7 Track D — Cross-artifact audit

Scope: relations spanning ≥2 of {image/board, signed message,
signature, published pubkey}. No candidate generation/search;
dead families (Exp #3 direct/permutation/orientation/PRNG,
Exp #4 combined F1/F2/F3/F5 + F4 aggregates, Exp #5 R2/R3,
seat 162 s/H direct) are cited, not rerun.

Canonical inputs: board 123/124 (pos189 red idx144, pos67
woman cook blind-confirmed 90/95%, sole mismatch pair 67/189
off by 1, author-side), Emoji 17.0 fq 0-based strip-FE0F,
4 exception pairs arm B indices ≥2048, exact z (seat 116),
r=x(kG), s=23 zero bytes+9 significant bytes, header 39 recid 0,
Q=02425afd…6650eb. Author #132: "obvious weird thing in the
picture", ~70%; #138/#140: everything in first post, <5 ms,
skills modular arithmetic/curve/basic CS.

Three-question gate for every proposal: (Q1) visible in first
post? (Q2) independently findable by another reviewer?
(Q3) specific falsifiable mathematical prediction?
All three yes = encoding hypothesis; otherwise observation.
Clue mortality: each proposal states what retires the clue
itself, not just one family.

No C instrument: every exact equality below is already
CI-measured (seats 161/162/165/167/168) or is definitional
arithmetic on published constants; a new instrument would
re-measure dead families. `trackd.c` becomes justified only
if a proposal below passes the gate with a named F.

---

HYPOTHESIS: D1. 17-`=` separator in signed message points to
Emoji 17.0, the list version making the board mirror exact.
SOURCE: first post #1 signed text (17 `=`, seat 165 census);
board mirror seats 161/167; version cliff 16.0→0/119,
17.0→123/124 canonical, 18.0→0/122 (seat 162/167 differential:
17→18 changes 255 indices).
OBSERVATION: separator count 17 = major version of the unique
emoji list under which idx(partner)=2047−bitrev11(idx) holds.
WHY_UNUSUAL: a signed-message typographic count coinciding
with an external standard's version that the image silently
depends on; author never names Unicode version.
MATHEMATICAL_INTERPRETATION: separator is a version pointer,
not a numeric parameter; board decoding coordinate system is
thereby first-post-determined.
PREDICTION: none new — the version was found by measurement
before this reading; the separator predicted nothing in
advance. Retrodiction only.
FALSIFICATION_CRITERION: clue dies if a complete derivation
assigns separator delimiter-only role, or if board proves
exact under another version with equal transcription support
(already excluded by differential audit).
INDEPENDENT_REVIEW: Q1 yes (countable in post). Q2 yes for
separator, no for link (reviewer must already know mirror
result). Q3 no (no forward prediction).
VERDICT: OBSERVATION, strongest cross-artifact coincidence,
post-hoc consistency not confirmation. Not the weird thing
(it is in the text, author said "in the picture").

HYPOTHESIS: D2. Image width 2048 = 2^11 = index space; exception
glyphs are exactly those with index ≥2048, marking boundary.
SOURCE: first post image 2048×2048 (seat 165 census, no
ancillary chunks); exceptions seats 161/162 (all 8 indices
3164–3559, all 248 regular <2048, max 2044, gap [2045,3163]
empty); #119 community distance-11 claim unconfirmed.
OBSERVATION: three 11-bit quantities coincide: pixel width,
mirror formula width bitrev11/2047, regular/exception split.
WHY_UNUSUAL: empty index gap and deliberate exception
placement (p≈2.6e-8) show boundary was engineered, not
emergent from glyph choice.
MATHEMATICAL_INTERPRETATION: 11-bit index is the board's
native word size; exceptions are out-of-band markers by
construction (legend/boundary proof), identity entropy ≈0.
PREDICTION: any true derivation treats regular tiles as
11-bit words and exceptions as non-data or separately-roled;
a derivation needing exception identity as 11-bit data
contradicts this.
FALSIFICATION_CRITERION: clue dies if verified derivation
uses exceptions as ordinary data words, or regular index
≥2048 appears under canonical transcription (excluded).
INDEPENDENT_REVIEW: Q1 yes. Q2 yes (width + exception
identity visible; index split needs list). Q3 weak (role
prediction, no numeric equality to test now).
VERDICT: OBSERVATION bordering structural fact. Explains
exception *placement*, not secret location. Candidate
component of weird thing, not whole answer.

HYPOTHESIS: D3. Small s (9 significant bytes) selects/encodes
board elements (9 bytes ↔ 9 of something; s bytes as indices).
SOURCE: signature first post; seat 003 inside-out point;
seat 162 signature bridge; Exp #4 F5 s-layer.
OBSERVATION: s=23 zero bytes + 5b890b292ba1abd9b1 (71 bits,
all odd); community nine-emoji point construction byte-exact
but author rejected Kangaroo inference.
WHY_UNUSUAL: random s small with p≈2^-185; constructed
backwards; 9 is a human-scale count matching board subsets.
MATHEMATICAL_INTERPRETATION: s bytes are selector/data layer
cross-referencing board; or construction-order artefact
(choose k, choose s, derive d) with s carrying no board data.
PREDICTION: pre-registered s-byte selection rule reproduces
board quantity exactly or oracle-HITs.
FALSIFICATION_CRITERION: already fired for tested forms:
seat 162 direct s/H vs exception/free-index relations clean
negative (hits at chance), Exp #4 F5 miss. Clue itself dies
only via complete derivation with s as pure construction
choice.
INDEPENDENT_REVIEW: Q1 yes. Q2 yes (zero bytes obvious).
Q3 yes in principle, but every specified form tested dead.
VERDICT: DEAD as tested selector family; s smallness remains
construction evidence, not board cross-reference. Do not
revive without new named rule (clue mortality).

HYPOTHESIS: D4. Signature equation itself links board to key:
R=aQ+bG with board-derived a,b (k=ad+b).
SOURCE: signature+pubkey first post; Exp #5 R2 (1221 frozen
coefficients, MISS, control 0); seat 168 Track B.
OBSERVATION: tautology a=r/s, b=z/s satisfies R=aQ+bG for any
valid signature — relation exists definitionally, carries
zero puzzle information.
WHY_UNUSUAL: author name kTimesG=k·G thematically points at
nonce point R; skills hint names curve arithmetic.
MATHEMATICAL_INTERPRETATION: only non-tautological,
source-justified (a,b) would be a discovery; none exists
(seat 166 R4: no STRONG coefficient).
PREDICTION: frozen source-supported (a,b) family HITs —
tested, missed.
FALSIFICATION_CRITERION: fired for F1∪F2. Clue (name-as-
pointer) dies if derivation is d-side structured.
INDEPENDENT_REVIEW: Q1 yes. Q2 yes. Q3 yes, tested dead.
VERDICT: DEAD family; kTimesG remains thematic observation.
"k planted" still hypothesis, symmetric reporting required.

HYPOTHESIS: D5. Board aggregates equal slices of r/s/z/Qx/
HASH160 (board as checksum of signature/pubkey).
SOURCE: Exp #4 Track C F4 (216 comparisons), seat 162;
board sum/xor/sumsq/exception sums vs 11/16/32-bit slices.
OBSERVATION: no 16/32-bit match; 11-bit matches at chance
under multiple comparisons.
WHY_UNUSUAL: would be the checksum model made concrete;
redundancy 5.3× invites it.
MATHEMATICAL_INTERPRETATION: board = F(external secret) for
simple algebraic F.
PREDICTION: exact aggregate equality at ≥16 bits.
FALSIFICATION_CRITERION: fired for tested aggregates/slices.
General checksum model unfalsifiable without named F
(seat 165 adversarial) and therefore not a hypothesis yet.
INDEPENDENT_REVIEW: Q1 yes. Q2 no (needs computation).
Q3 yes, tested dead in specified forms.
VERDICT: DEAD as specified; checksum-in-general = standing
unfalsifiable alternative, wins nothing by default.

HYPOTHESIS: D6. Message parody phrase swaps name the cross-
artifact method ("modular values", "fractional", "spacestamps
…carefully measuring", "phylo-based proof-of-equivalence",
"minimal structure", "prevent private key recovery").
SOURCE: signed text first post (PUZZLE.md §1); author skills
#140; "no hashing" #1 despite z being a digest.
OBSERVATION: every swapped phrase is arithmetic/geometry/
proof vocabulary; spiral = phylo/spacestamp; mirror =
proof-of-equivalence between arms.
WHY_UNUSUAL: parody edits are systematic, not random jokes;
"no loose ends" implies each swap load-bearing.
MATHEMATICAL_INTERPRETATION: phrases are method labels:
modular arithmetic on measured positions, equivalence proof
between paired tiles. No phrase names a coefficient/modulus.
PREDICTION: a derivation whose steps map 1:1 onto phrases in
order, stated before solving — currently unstateable, hence
no test.
FALSIFICATION_CRITERION: clue dies if complete derivation
uses none of the named concepts (e.g. pure lookup/brute
force), or author assigns phrases flavour role.
INDEPENDENT_REVIEW: Q1 yes. Q2 yes (swaps visible vs
whitepaper). Q3 no (no numeric prediction).
VERDICT: OBSERVATION. Supports modular/equivalence framing
already used; generates no new relation. "Fractional"
(c=d/k adjacency) is community inference, unconfirmed.

HYPOTHESIS: D7. Coin position/geometry encodes cross-artifact
quantity (centre offset, nose #1 / pointing-up #11 distances,
bar count) equal to a signature/message number.
SOURCE: image first post; seat 165 census; community #119
(distance 11, 2^11=2048), #133 (coin under nose, extra bars)
both unconfirmed; seat 016 spiral fit.
OBSERVATION: coin sole colour element, spiral centre; nose
draw #1, pointing-up #11 in transcription order.
WHY_UNUSUAL: only non-grey, non-emoji element; author
"obvious weird thing in the picture" most naturally visual.
MATHEMATICAL_INTERPRETATION: coin = origin marker only, or
coin measurement = named puzzle quantity exactly.
PREDICTION: pre-named coin measurement equals pre-named
quantity beating rotated/shuffled controls — no such pair
has been specified from source; specifying now from measured
values would be post-hoc.
FALSIFICATION_CRITERION: any specified equality failing its
control kills that claim; coin-as-data dies via complete
derivation with coin as origin/decoration.
INDEPENDENT_REVIEW: Q1 yes. Q2 yes for coin salience, no
for any specific measurement. Q3 not yet (no frozen pair).
VERDICT: OBSERVATION, largest unresolved visual candidate
for weird thing; Track A owns measurement, Track D records
no cross-artifact equality currently justified.

HYPOTHESIS: D8. 256 tiles ↔ 256-bit scalar; 124 free pairs +
4 exceptions ↔ bit budget of k.
SOURCE: image + signature/pubkey; seat 162 information
(1352.80 bits capacity, 1-bit/pair+exceptions max 238.4<256
dead; need 2.065 bits/pair).
OBSERVATION: tile count equals scalar bit length exactly.
WHY_UNUSUAL: 256 is both board size and curve security size;
author chose spiral count, could have been any number.
MATHEMATICAL_INTERPRETATION: one bit per tile — already
refuted in pair-orientation form; or count is thematic.
PREDICTION: 1-bit/tile extraction HITs — orientation/mixed
families (Exp #3 H4/H5) missed; capacity arithmetic kills
1-bit/pair outright.
FALSIFICATION_CRITERION: fired for 1-bit forms. Count-as-
clue dies via derivation with unrelated bit budget.
INDEPENDENT_REVIEW: Q1 yes. Q2 yes. Q3 yes, tested dead.
VERDICT: DEAD as encoding; count coincidence observation.

HYPOTHESIS: D9. Header 39 / recid 0 (R even-y) ↔ board
orientation bit or arm assignment.
SOURCE: signature header first post; board orientation
seat 162/164 (orientation alone <256 bits, dead).
OBSERVATION: recid fixes sign of k (k vs n−k); board has
124 orientation bits, vastly more than 1 sign bit.
WHY_UNUSUAL: sign ambiguity is the one bit check-k cannot
resolve; board could in principle supply it.
MATHEMATICAL_INTERPRETATION: one named board bit = recid.
PREDICTION: none testable until k candidate exists; any of
124 bits could be post-hoc matched to recid 0 (p=1/2 each).
FALSIFICATION_CRITERION: untestable now; claim dies if
derivation resolves sign without board.
INDEPENDENT_REVIEW: Q1 yes. Q2 no. Q3 no (no pre-named bit).
VERDICT: OBSERVATION, non-evidence. Recorded to prevent
post-hoc sign-bit claims after any future HIT.

---

## Gate summary

| ID | Q1 visible | Q2 independent | Q3 falsifiable | Status |
|----|-----------|----------------|----------------|--------|
| D1 17=Emoji17 | yes | partial | no | observation |
| D2 2048/11-bit | yes | yes | weak | structural observation |
| D3 s-selector | yes | yes | yes, dead | dead family |
| D4 R=aQ+bG | yes | yes | yes, dead | dead family |
| D5 aggregates | yes | no | yes, dead | dead as specified |
| D6 phrase swaps | yes | yes | no | observation |
| D7 coin quantity | yes | partial | not frozen | observation |
| D8 256 tiles | yes | yes | yes, dead | dead encoding |
| D9 recid bit | yes | no | no | non-evidence |

## Verdict

No cross-artifact proposal passes all three gate questions
with a live, specific prediction. Every falsifiable form
specified to date is dead; every surviving item (D1, D2, D6,
D7) is an observation without a forward numeric prediction.
The reproducible cross-artifact relations that do exist are
definitional (signature equation, exact z, r=x(kG)) or
structural (11-bit boundary, Emoji 17.0 coordinate system) —
none identifies the "obvious weird thing", which author
located *in the picture*, favouring Track A/B referents over
cross-artifact ones. Exit condition for Track D: honest
negative — available first-post evidence yields no new
independently reproducible cross-artifact relation; expanding
candidate search on D1–D9 without a new named F/rule would
violate clue mortality.
