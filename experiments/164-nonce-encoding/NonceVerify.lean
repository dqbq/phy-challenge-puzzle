/-
Seat 164 — Lean spec for cryptographic verification (core Lean,
no Mathlib). Companion to verify.c in this directory.

What is proved, at algebra level:
1. If a candidate nonce k passes the check-k test (x(k·G) = r,
   abstracted as a hypothesis) and d is defined by r·d = s·k − z
   with r ≠ 0, then the ECDSA signature equation s·k = z + r·d
   holds — i.e. (r, s) is a valid signature on message digest z
   under the key whose nonce is k.
2. That d is unique: any d' satisfying the equation equals d.
   So a check-k hit determines the key; there is no second
   candidate to guess between.
3. Conversely, any (k, d) satisfying the signature equation with
   r ≠ 0 has r·d = s·k − z, so the derivation d = (s·k − z)/r
   used by the harness recovers exactly that d.

The curve facts (x(k·G) = r, compress(d·G) = target) are checked
by verify.c; this file proves the algebra that makes a hit
decisive. No scalar value appears anywhere.
-/

/-- Abstract check-k predicate: the x-coordinate of k·G equals r.
    Kept abstract — the curve computation lives in verify.c. -/
def CheckK (xCoord : Int → Int) (k r : Int) : Prop :=
  xCoord k = r

/-- 1. Signature equation from a check-k hit and the definition
    of d. The hypothesis `hk` is what verify.c establishes;
    `hd` is how d is derived from k once z is known (seat 116). -/
theorem signature_equation_of_check_k
    {xCoord : Int → Int} {k r s z d : Int}
    (_hk : CheckK xCoord k r)
    (hd : r * d = s * k - z) :
    s * k = z + r * d := by
  omega

/-- 2. Uniqueness: the derived d is the only value satisfying
    the signature equation for this k. -/
theorem key_unique_of_check_k
    {xCoord : Int → Int} {k r s z d d' : Int}
    (_hk : CheckK xCoord k r)
    (hr : r ≠ 0)
    (hd : r * d = s * k - z)
    (hd' : s * k = z + r * d') :
    d' = d := by
  have h : r * d' = r * d := by omega
  exact Int.eq_of_mul_eq_mul_left hr h

/-- 3. Converse: the derivation recovers any key that satisfies
    the signature equation. Nothing is lost by checking k first
    and deriving d, instead of checking d directly. -/
theorem derivation_recovers_key
    {k r s z d : Int}
    (h : s * k = z + r * d) :
    r * d = s * k - z := by
  omega

/-- 4. Sign symmetry of check-k, algebra side: if k satisfies
    the equation with key d, then −k satisfies the mirrored
    equation with the same r and negated s-side, which is why
    x(k·G) = x((−k)·G) gives exactly two nonce preimages
    (k and n−k) and the false-positive rate is 2/n, not 1/n.
    The curve identity x(−P) = x(P) itself is verify.c's domain. -/
theorem neg_nonce_equation
    {k r s z d : Int}
    (h : s * k = z + r * d) :
    s * (-k) = -(z + r * d) := by
  calc s * (-k) = -(s * k) := Int.mul_neg s k
    _ = -(z + r * d) := by rw [h]
