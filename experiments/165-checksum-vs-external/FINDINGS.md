# Seat 165 — Experiment #4: board-as-checksum vs external nonce

Oracle V2 gate passed first (CI 52457591557, ASan/UBSan clean):
tri-state HIT/MISS/ERROR, range+strict hex, x(kG) mod n,
positive+negative KATs.

Tracks: A board verifier (identifiability: checksum undefined
without F; M2-simple falsifiable), B first-post audit (3 artifacts,
loose ends: 17-= separator, headline/date, coin, exceptions,
pos189; PNG no metadata channel), C combined families
(1015 candidates + 543 negative control), math review
(k planted secret, d derived; R1-R10 families), adversarial
(checksum unfalsifiable as stated; controls required).
CI verdict pending this commit.

CI verdict: GREEN 52457678768. Track C hits 0 (803 unique,
1606 checks, control 0). Track A measurements only, T6 0/4.
Track B census confirms PNG no ancillary chunks.
MathReview Lean OK. No reproducible finding -> no batch expand.
Next candidates per math review: R2 point relations, R3 CRT.
