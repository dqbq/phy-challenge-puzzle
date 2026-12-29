# Reviewer 2 (math) — freeze snapshot + Oracle V2 audit

Scope honoured: only `SNAPSHOT.md` and `tools/oracle.c` read.
No candidate search.

## Classification audit

Mostly correct; three overclaims to fix:

1. **Pos189 RED / pos67 woman cook under "Proven" — overclaim.**
   Blind-reviewer confidence (90/95%) and a grey-median frozen
   rule are strong evidence, not proof: both depend on rendering
   pipeline assumptions and human/agent judgement. Move to
   **Strongly supported**. Consequently canonical 123/124 is
   proven *conditional on that transcription*, not unconditional.
   Snapshot should state the conditionality in the Proven line.
2. **Dead list scope.** "Direct index, permutation/rank, ..."
   reads as whole families dead. Only the enumerated finite
   subfamilies (counts given for R2/R3 only) met rejection
   criteria. Add "as enumerated (family sizes in seat reports)"
   or counts per family; otherwise a future variant is wrongly
   pre-killed — the mirror image of clue-recycling.
3. **p-values in Strongly supported** (2.6e-8 placement,
   2^-185 small s): arithmetic for small s is right
   (s < 2^71 of ~2^256 range), but both are model-dependent
   (uniform placement / uniform s). Label the null model
   inline; "deliberately constructed" is inference, correctly
   not in Proven.

Correctly placed: k-planted, verifier-vs-carrier, weird-thing,
coin/separator/headline, encoding all Open; author-side
exception Strongly (cause unresolved stated); mirror/exception/
orbit counts and public crypto data Proven as measurements.

## Oracle V2 audit

Correct: tri-state HIT/MISS/ERROR with distinct exit codes
(0/1/2); scalar range 1<=s<n enforced in parse and in
check_d/check_k/mul_g; strict hex (length cap, isxdigit,
BN_hex2bn consumed==len); check_k compares x(kG) mod n == r
via BN_nnmod — ECDSA-correct, incl. x>=n wrap case;
check_d full compressed-point equality; scalar never printed;
BN_clear_free on parsed candidate; selftest KATs 1G, 2G,
MISS cases, positive check-d, 0/n/n+1/malformed rejection.

Gaps (none fatal):
- **No positive check-k KAT.** Comment claims "k=2 x mod n vs
  G2 x" but no such test runs; check_k HIT path is untested.
  Add check_k against a synthetic r (parameterise like
  check_d_target) — the HIT branch is the one that matters.
- check_d_target bypasses explicit scalar_valid (mul_g covers
  it) — fine, but note asymmetry.
- Deprecated low-level EC API (OpenSSL 3): works, lifecycle
  handled; bench scalar increments without range guard
  (unreachable in practice from 0x12345678).
- No constant-time claims made or needed for public-candidate
  checking; candidate secrecy rests on no-echo, which holds.

Verdict: oracle fit as gate, pending positive check-k KAT.

## Stop condition

Directionally sufficient, under-specified. Missing:
family-size publication, same-run negative/synthetic-positive
controls, independent reimplementation, clue-mortality clause,
and who adjudicates "source-grounded" (self-certification by
the proposing agent would void the freeze). Add those five
and the freeze is enforceable; as written it is a norm, not
a gate.
