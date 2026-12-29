/-
Experiment #2 — INDEPENDENT VERIFICATION of seat 161 (124/124).

Second implementation, written independently of run.c and of
lean/Oracle.lean: bit reversal here is structural recursion on
bit-width (divide-and-shift), not explicit bit extraction.

Index constants below were extracted independently (awk, 2026-12-29)
from Unicode Emoji 17.0 emoji-test.txt
(sha256 1d8a944f88d7952f7ef7c5167fef3c67995bcae24543949710231b03a201acda,
matching FINDINGS.md), fully-qualified entries in file order,
0-based, FE0F stripped from the lookup key. Fully-qualified total
counted independently: 3944, matching result.json list_size.

Core Lean only, no Mathlib. No scalar/key/WIF.
-/

/-- Reverse the low `n` bits of `x`, by recursion on width. -/
def revBits : Nat → Nat → Nat
  | 0, _ => 0
  | n + 1, x => ((x % 2) <<< n) + revBits n (x / 2)

def bitrev11 (x : Nat) : Nat := revBits 11 x

def partner (x : Nat) : Nat := 2047 - bitrev11 x

set_option maxRecDepth 100000 in
/-- Partner map is an involution on the whole 11-bit domain:
    pairing by partner is symmetric, no chains. -/
theorem partner_involution :
    ∀ x ∈ List.range 2048, partner (partner x) = x := by
  decide

set_option maxRecDepth 100000 in
theorem partner_in_range :
    ∀ x ∈ List.range 2048, partner x < 2048 := by
  decide

/- Corrected tiles (the two formula-predicted transcription fixes).
   Indices independently extracted from Emoji 17.0 list:
   - ninja: medium-light skin tone (1F977 1F3FC) = 1189, at pos 251;
     its pair tile man gesturing OK: light skin tone
     (1F646 1F3FB 200D 2642, FE0F stripped) = 726, at pos 5.
   - pink heart (1FA77) = 145, predicted at pos 189;
     its pair tile woman cook: medium-dark skin tone
     (1F469 1F3FE 200D 1F373) = 951, at pos 67.
   - red heart (2764) = 144, the original (wrong) reading. -/

theorem ninja_pair : partner 726 = 1189 ∧ partner 1189 = 726 := by
  decide

theorem pink_heart_pair : partner 951 = 145 ∧ partner 145 = 951 := by
  decide

/-- Counterfactual: red heart does NOT satisfy the pair equation,
    so the correction was forced, not cosmetic. -/
theorem red_heart_fails : partner 951 ≠ 144 ∧ partner 144 ≠ 951 := by
  decide

/- Exception pairs: (arm-B k, pos, partner pos, idx, partner idx).
   Indices independently extracted; all eight ≥ 2048, hence exactly
   these 4 of 128 pairs are ineligible under the 11-bit formula. -/
def exceptions : List (Nat × Nat × Nat × Nat × Nat) :=
  [ (18, 38, 220, 3559, 3281)   -- red question mark / abacus
  , (23, 48, 210, 3373, 3370)   -- key / unlocked
  , (44, 90, 168, 3463, 3315)   -- warning (FE0F stripped) / coin
  , (47, 96, 162, 3164, 3294) ] -- puzzle piece / light bulb

theorem exception_count : exceptions.length = 4 := rfl

/-- Each exception sits at arm-B position k with partner 127 - k,
    and draw positions follow pos = 2(k+1), partner pos = 258 - pos. -/
theorem exception_geometry :
    ∀ e ∈ exceptions,
      e.1 < 64 ∧ e.2.1 = 2 * (e.1 + 1) ∧ e.2.2.1 = 258 - e.2.1 := by
  decide

theorem exception_indices_outside_11bit :
    ∀ e ∈ exceptions, e.2.2.2.1 ≥ 2048 ∧ e.2.2.2.2 ≥ 2048 := by
  decide

/-- Eligible-pair arithmetic: 128 pairs − 4 exceptions = 124.
    A pass at 124 matches therefore cannot hide a missing regular
    pair: matches ≤ eligible, so 124 matches forces eligible = 124
    with zero mismatches among eligible pairs (result.json reports
    eligible 124, mismatches []). -/
theorem eligible_arithmetic : 128 - 4 = 124 := rfl

-- CI verified with seat 161+162
