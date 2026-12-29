/-
Seat 165 — Lean companion to reports/math-review.md (core Lean,
no Mathlib, no ring tactic; omega only on linear goals).

Algebra level only; curve facts (x(kG) = r, dG = Q) live in
verify.c. Proved here:
1. Small s does not imply small k: the equation shape
   s * k = z + r * d is satisfiable with s = 1 and k
   arbitrarily large. Bit-length of s constrains neither
   secret; it constrains only the ratio (z + r d) / k.
2. k is unique given (s, z, r, d) with s ≠ 0, and d is
   unique given (s, z, r, k) with r ≠ 0. So checking one
   role determines the other; there is no second candidate.
3. Linear k–d relation substitution: if k = a * d + b and
   s * k = z + r * d, then (s * a - r) * d = z - s * b,
   the linear equation a solver would actually solve (R2 in
   the report). Stated with the product s * a kept symbolic;
   proof is linear once s * (a * d) is rewritten by
   associativity.
No scalar value from the puzzle appears anywhere.
-/

/-- 1. Small s, arbitrarily large k: for every bound B there
    are integers satisfying the signature equation shape
    with s = 1 and k > B. Hence "s is 71-bit" implies
    nothing about the size of k (or d). -/
theorem small_s_not_small_k (B : Int) :
    ∃ s k z r d : Int,
      s = 1 ∧ k > B ∧ s * k = z + r * d := by
  refine ⟨1, B + 1, B + 1, 1, 0, rfl, by omega, by omega⟩

/-- 2a. k unique given the rest, s ≠ 0. -/
theorem k_unique {s k k' z r d : Int}
    (hs : s ≠ 0)
    (h : s * k = z + r * d)
    (h' : s * k' = z + r * d) :
    k' = k := by
  have hmul : s * k' = s * k := by omega
  exact Int.eq_of_mul_eq_mul_left hs hmul

/-- 2b. d unique given the rest, r ≠ 0. -/
theorem d_unique {s k z r d d' : Int}
    (hr : r ≠ 0)
    (h : s * k = z + r * d)
    (h' : s * k = z + r * d') :
    d' = d := by
  have hmul : r * d' = r * d := by omega
  exact Int.eq_of_mul_eq_mul_left hr hmul

/-- 3. R2 linear relation: k = a * d + b substituted into
    s * k = z + r * d gives (s * a - r) * d = z - s * b.
    The nonlinear terms s * a and s * b are kept symbolic;
    after rewriting s * (a * d) = (s * a) * d the goal is
    linear in the atoms (s * a) * d, r * d, s * b, z. -/
theorem linear_relation_substitution {s k z r d a b : Int}
    (hk : k = a * d + b)
    (h : s * k = z + r * d) :
    (s * a - r) * d = z - s * b := by
  have h1 : s * k = (s * a) * d + s * b := by
    rw [hk, Int.mul_add, ← Int.mul_assoc]
  have h2 : (s * a - r) * d = (s * a) * d - r * d :=
    Int.sub_mul (s * a) r d
  omega
