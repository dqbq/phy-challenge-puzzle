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
