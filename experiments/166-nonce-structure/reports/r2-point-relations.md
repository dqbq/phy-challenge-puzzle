# Experiment #5 Track R2 — Point relations R = aQ + bG

Status: spec frozen before test; C instrument written, CI-only
(not run locally). No commit by this track.

## Hypothesis and its limit

Q = dG (published), R = kG with x(R) = signature r, header 39
(recovery id 0, compressed) fixes R's y-parity even, so R is a
fully determined point, not only an x-coordinate.

R = aQ + bG  <=>  k = a*d + b (mod n): a linear nonce/key
relation. A match is a discovery ONLY if (a,b) has independent
source justification; the relation alone proves nothing, since
for any k,d such (a,b) exist in abundance.

**Tautology excluded:** the signature equation s*k = z + r*d
gives k = (r/s)*d + z/s identically. Coefficients a = r*inv(s),
b = z*inv(s) (and algebraic rearrangements) satisfy R = aQ + bG
by construction for every valid signature. They are NOT tested
as hypotheses; testing them would be a false positive by design.
This also means "k planted, d derived" is a working hypothesis,
not a fact: R2 tests nonce-side structure without assuming it.

## Frozen coefficient family (source-supported only)

Structural integers published in / directly counted from the
first post and board, each with its source:

| value | source |
|---|---|
| 0, 1, 2 | identity / two arms |
| 4 | exception pairs |
| 8 | exception object glyphs; ASCII-8 cat incident |
| 9 | significant s bytes |
| 11 | index bits (2048 = 2^11); nose-to-coin distance claim |
| 17 | '=' separator length; Emoji 17.0 pinned list |
| 18, 23, 44, 47 | exception pair k values (arm B) |
| 23 | s leading zero bytes (also exception k) |
| 39 | signature header byte |
| 64 | pairs per arm |
| 124 | regular pairs |
| 128 | total pairs |
| 256 | tiles |

S = {0} ∪ {±v : v in table above} — 33 values.
Family F1: a in S, b in S → 1089 point computations.
(a=0 is the b-only control: k=b small; b=0 is k=a*d.)

Family F2 (published-scalar coefficients): a in {s, -s, r, -r},
b in S → 132 computations. Justification: s and r are the only
published scalars; k = s*d + b or k = r*d + b are the simplest
nonce/key linear relations the signature data itself suggests.
Note a=r or a=s alone is not the tautology above (which needs
a = r/s with matching b = z/s).

Total: 1221 candidates, finite, frozen. No other coefficients,
no search extension after seeing results; a miss kills only
F1 ∪ F2.

## Reporting: equality vs sign ambiguity

Each candidate P = aQ + bG is classified separately:
- HIT_R: P == R exactly (full point equality, even-y R).
- HIT_NEG_R: P == -R (x matches r, y-parity flipped;
  corresponds to k' = -k, i.e. -(a*d+b); sign-ambiguous hit,
  weaker, reported separately, not conflated with HIT_R).
- MISS otherwise.
x-only matching is exactly HIT_R ∪ HIT_NEG_R and is never
reported as full equality.

## Controls

- Selftest: a=0,b=1 must give G (known x); a=1,b=0 must give Q.
- Negative control: same family against R' built from x = r+1
  (even y if on curve, else skip control): expected 0 hits.
  A control hit invalidates the harness, not the puzzle.
- False-positive expectation: ~1221 * 2 / n ≈ 10^-74; any hit
  in F1/F2 is conclusive for that (a,b), subject to the
  independent-justification caveat above and to final
  verification dG = Q_published / x(kG) = r via Oracle V2
  before any payout step. Scalar k/d never printed; (a,b) are
  public small/published values and may be labelled on hit.

## Interpretation rules (frozen)

- HIT_R in F1: linear relation with structural coefficients;
  escalate to derivation reconstruction (why those a,b from
  source), then Oracle V2 verification stage separately.
- HIT_NEG_R only: sign-flipped relation; same escalation,
  labelled sign-ambiguous.
- All MISS: F1 ∪ F2 dead. No coefficient widening in this
  track; R2 reopens only with new source-supported coefficients
  from R4 source audit.
