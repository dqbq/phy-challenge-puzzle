# Seat 169 Track A — Visual anomaly audit

Creator #132 (2026-12-20): "I'm still amazed on how no one noticed
the obvious weird thing in the picture." Canonical board 123/124,
Emoji 17.0 pinned. No candidate generation. Gate per proposal:
(1) visible in first post? (2) independent reviewer finds same?
(3) falsifiable math prediction? All three required for clue status.

Measured base (prior seats): 2048x2048 RGBA, sqrt-phyllotaxis
sign -1, 240/256 cells covered, Spearman(n,radius)=0.9978, arms
alternate (seat016); PNG IHDR+412 IDAT+IEND, no ancillary chunks,
all-Up filters, grey px 4,172,054 vs colour px 22,250,
alpha!=255 px 3,757,332 (seat165 trackb census). tracka.c
re-measures colour bbox/centroid + quadrant density in CI.

## A1 Gold coin is the only colour
HYPOTHESIS: Coin is the weird thing / origin marker.
SOURCE: First post image; seat165 census.
OBSERVATION: 256 grey emojis, one gold coin; colour px ~0.5% of
foreground. Community guesses: coin under a nose, extra vertical
bars (#133, unconfirmed).
WHY_UNUSUAL: Single colour element in a deliberately grey board.
MATHEMATICAL_INTERPRETATION: Coin = spiral origin / n=0 anchor,
or carries data in its rendering.
PREDICTION: Colour centroid coincides with fitted spiral centre
within glyph radius; or coin pixel pattern differs from stock
Bitcoin glyph rendering in a countable way.
FALSIFICATION_CRITERION: Centroid offset >1 glyph radius from
centre AND coin matches stock glyph -> retire coin-as-data.
INDEPENDENT_REVIEW: Any viewer sees it (gate1,2 pass); prediction
is measurable (gate3 pass as test, not yet as result).
VERDICT: OBSERVATION, testable; not yet a clue.

## A2 All-grey rendering destroys tone colour but keeps tone order
HYPOTHESIS: Greyscale is the weird thing: identity must be
recovered by luminance/normalisation, hiding index structure.
SOURCE: First post image; author skin-tone hints.
OBSERVATION: Tones survive only as grey level (pos189 median 90
red vs pink band 156-212; pos67 woman cook confirmed blind).
WHY_UNUSUAL: Emoji puzzles normally keep colour; greying 256
tiles is a deliberate information transform.
MATHEMATICAL_INTERPRETATION: Grey = deterministic function of
colour glyph; mirror relation lives in index space, not pixels.
PREDICTION: A single desaturation formula maps stock glyph
colours to measured medians for all reference hearts within
tolerance.
FALSIFICATION_CRITERION: No single formula fits references ->
pipeline is per-glyph/manual, grey-as-channel retired.
INDEPENDENT_REVIEW: Visible to all (1,2); formula fit falsifiable (3).
VERDICT: Strongest visual anomaly; still observation until fit shown.

## A3 Spiral is phyllotaxis, not rings/grid
HYPOTHESIS: Golden-angle layout is the weird thing.
SOURCE: Image; seat004/016.
OBSERVATION: r~sqrt(n), angle step -137.508deg, arms alternate,
256 = 2^8 not Fibonacci.
WHY_UNUSUAL: Decorative spirals usually Archimedean; sqrt density
keeps spacing uniform.
MATHEMATICAL_INTERPRETATION: Ordering layer only; geometry alone
makes emoji identity decoration, contradicting tone hints.
PREDICTION: Fitted step equals golden angle within measurement
error, not 98/256 turn.
FALSIFICATION_CRITERION: Step fits rational turn better -> phi
reading retired.
INDEPENDENT_REVIEW: Not obvious to casual viewer (gate2 weak);
measurable (3).
VERDICT: OBSERVATION; "obvious" fits poorly.

## A4 Mirror pairs are not visually paired
HYPOTHESIS: Weird thing = pairs related in index space are
scattered in image space (mean partner angle 89.4deg, seat162).
SOURCE: Board + Emoji 17.0 indices.
OBSERVATION: 123/124 pairs satisfy 2047-bitrev11(idx); partners
not opposite/adjacent visually.
WHY_UNUSUAL: A designed pairing usually shows spatially.
MATHEMATICAL_INTERPRETATION: Pairing is algebraic checksum/
carrier, invisible by design.
PREDICTION: Partner angular separation uniform vs control boards.
FALSIFICATION_CRITERION: Separation clustered -> spatial pairing
was intended, index relation secondary.
INDEPENDENT_REVIEW: Not visible in first post alone (gate1 fail
for "in the picture" as pure visual).
VERDICT: Real structure, but not the *visual* weird thing.

## A5 Exceptions all in one arm, thematic objects
HYPOTHESIS: 8 object glyphs are visual legend/markers.
SOURCE: Image + transcription; seat162 placement p~2.6e-8.
OBSERVATION: All 8 in arm B, 4 complete pairs, idx>=2048,
no shared transform.
WHY_UNUSUAL: Only non-people/smileys; deliberate placement.
MATHEMATICAL_INTERPRETATION: Markers delimit the 11-bit region.
PREDICTION: Exception positions reproducible from a stated rule
(e.g. k set {18,23,44,47} from external data).
FALSIFICATION_CRITERION: No rule after audit -> legend/decoration,
retire as encoding.
INDEPENDENT_REVIEW: Objects visible (1,2); rule prediction open (3 partial).
VERDICT: OBSERVATION.

## A6 Empty regions / alpha background
HYPOTHESIS: Transparency/empty area encodes something.
SOURCE: PNG census seat165.
OBSERVATION: alpha!=255 on 3.76M px; no ancillary chunks.
WHY_UNUSUAL: Large transparent field around spiral.
MATHEMATICAL_INTERPRETATION: Alpha channel as data carrier.
PREDICTION: Alpha values in background are exactly {0,255} or
follow glyph antialiasing only.
FALSIFICATION_CRITERION: Background alpha trivial -> retired.
INDEPENDENT_REVIEW: Not visually obvious (gate2 fail).
VERDICT: Likely dead; tracka.c alpha0 count checks in CI.

## A7 Face valence gradient (happy top / sad bottom)
HYPOTHESIS: Community guess #133.
SOURCE: #133 speculation, unconfirmed.
OBSERVATION: Unmeasured.
WHY_UNUSUAL: Would be semantic ordering.
MATHEMATICAL_INTERPRETATION: Valence = function of angle/radius.
PREDICTION: Valence score correlates with y-coordinate beyond
shuffle control.
FALSIFICATION_CRITERION: Correlation within control -> retired.
INDEPENDENT_REVIEW: One guesser only (gate2 fail so far).
VERDICT: OBSERVATION, weak.

## Track verdict
No visual anomaly passes all three gates as a cryptographic clue
yet. A2 (greyscale transform) and A1 (coin) are the only
"obvious in the picture" candidates; both need the stated
measurement (desaturation fit; coin centroid vs centre) before
any encoding claim. A4 is proven structure but invisible, so it
is probably not what #132 meant. Clue-mortality: A6/A7 retire on
trivial/control results.
