# Experiment #4 — Independent mathematical review

Seat 165, math-review track. Spec-first: this file states the
mathematics and the candidate families **before** any of them is
tested. No candidate was generated or checked by this track.
C+Lean only; companion `MathReview.lean` (core Lean, algebra
level). No key/WIF anywhere.

Established inputs (repo): `r = 4775bc7c…06b2f8` (full-size),
`s = 0x5b890b292ba1abd9b1` (71 bits, 23 leading zero bytes),
exact signed text and therefore `z` recovered (seat 116),
compressed `Q = 02425afd…6650eb`, mirror board 122/124
independent + pos 189 unresolved, Experiment #3 families
(direct index, permutation/rank, orientation/mixed, simple
PRNG/LCG generation of indices) dead at 0 hits, CI
`52457029040`. Creator constraints treated as constraints,
not proof: ~4 ms solve, skills "modular arithmetic,
Bitcoin's curve, basic computer science", "no loose ends,
no hashing", everything in the first post.

## 1. What small `s` actually constrains

ECDSA, group order `n` (prime), all arithmetic mod `n`:

```
s = k^-1 (z + r d)        <=>        s k - r d = z
r = x(k G) mod n          Q = d G
```

Unknowns `k, d`; knowns `r, s, z, Q`. Two equations
(one algebraic, one curve) for two unknowns — the system is
already determined; the puzzle is purely *representation*:
some public data must name `k` or `d` in a form we can
compute. Small `s` is one scalar fact:

- `s < 2^71`, so `(z + r d) / k ≡ s (mod n)` has a small
  representative. Equivalently there is an integer `t` with
  `z + r d - s k = t n` over the integers.
- It does **not** imply `k` small, `d` small, `k` 71-bit, or
  any bit-length for either secret. `s^-1 mod n` is a
  full-size, unstructured number; `k = s^-1 (z + r d)` is
  full-size for generic `d`. Lean companion proves the
  abstract point: `s = 1` is compatible with arbitrarily
  large `k` in the same equation shape.
- For random `k, d` and fixed `z`, `P(s < 2^71) ≈ 2^-185`.
  Small `s` is therefore certainly *chosen*, and its 9
  significant bytes are either data or a by-product of a
  chosen construction (Section 2).
- Measured aside (to be re-verified in CI by a C instrument
  before use): `s = 1688528742582881868209 =
  1861 × 65099 × 13937592646231`. Two small factors and a
  44-bit prime. A random 71-bit odd integer has a nontrivial
  chance of small factors, so this is a lead, not a finding;
  but `1861` is in emoji-index range and factorisation of a
  71-bit integer is a "basic CS / modular arithmetic" scale
  operation. Any use must be pre-registered (Section 4).

## 2. Construction order: `k` is the planted secret, `d` is derived

Which orders can an author actually execute? `z` is a hash
of the message: it can be computed, never chosen (choosing
`z` = hash preimage). `r` is determined by `k` through the
curve. Enumerate choices of two free variables:

| Author chooses | Then | Feasible? |
|---|---|---|
| `k`, `s` | `r = x(kG)`, `d = r^-1 (s k - z)`, `Q = dG` | **Yes, trivially** |
| `k`, `d` | `r = x(kG)`, `s = k^-1 (z + r d)` | Yes, but `s` small with prob. `2^-185` — excluded |
| `s`, `d` | need `k = s^-1 (z + r d)` with `r = x(kG)` | Fixed-point / discrete-log hard — excluded |
| `s`, `r` | `k` from `r` is discrete log | Excluded |
| `d`, `r` | same | Excluded |
| message (grind `z`) | need `z = s k - r d` exactly | Hash preimage, `2^-185` grind — excluded |

Conclusion: with overwhelming probability the author chose
**`k` first and `s` second** (in some order), computed `r`
from `k`, derived `d`, and funded `Q = dG`. Consequences:

1. **`d` is unstructured derived noise.** Any hypothesis of
   the form "`d` is a simple/structured/encoded value" is
   almost certainly false, unless the structure is in `k`
   and `s` jointly. Candidate generation should target `k`
   (check `x(kG) = r`), deriving `d` only for confirmation.
   Experiment #3 checked both roles; future families can
   halve cost and, more importantly, halve the hypothesis
   space by dropping `d`-side readings.
2. **`Q` is likewise unstructured**; no information in its
   coordinates beyond confirmation.
3. The planted, recoverable object is `k`'s *representation*,
   and `s`'s 9 bytes are the second chosen object — data,
   selector, or checksum material. The board (1364-bit
   capacity, ~1100 bits redundancy, without-replacement
   orbits, thematic exceptions) is far larger than needed to
   name `k`; consistent with checksum/selector/coefficient
   roles, or with naming `k` in a redundant code.
4. `r` looking random is expected under every `k`-first
   construction and carries no signal.

Caveat: author could choose `k` and `d` and then *search*
over a parameterised family of `k` (e.g. `k = f(i)`,
`i = 0, 1, …`) until `s` is small — that is a `2^185`
search, excluded. Search over message variants likewise.
The table stands.

## 3. Representation possibilities for `k`, by mathematical type

Distinct types, each consistent with 4 ms (O(1) to ~10^4
curve multiplications; our harness does ~2844 candidates/s
single-threaded, so 4 ms ≈ a handful of candidates, or a
closed-form computation plus one check), no hashing, and
the stated skills. Dead Experiment #3 families are excluded
and not re-listed. Order is by prior, given Section 2.

**R1. `k` is a closed-form rational function of public
scalars.** `k = P(r, s, z, n, p, Gx, Gy, Qx, Qy, HASH160,
…) / Q(…)` mod `n` with small integer coefficients — e.g.
`k = s^-1`, `r/s`, `z/s`, `(z+r)/s`, `s^2`, `s^-2`, `r z / s`.
"Modular arithmetic" as a named skill points here first.
Finite family must be enumerated in advance (monomials up
to stated degree in stated variables, coefficients in a
stated small set); size grows combinatorially, so the spec
must cap degree/coefficients before testing.

**R2. Algebraic relation between `k` and `d`.** Author
chooses `k` as a function of a chosen seed and `d` comes
out related, or chooses the relation directly:
`k = a d + b` (small `a, b`), `k = d^-1`, `k = d^2`,
`k = -d`, `k = d + s`, etc. Substituting into
`s k - r d = z` gives a linear/quadratic equation for `d`
(resp. `k`) — solvable in closed form, checkable against
`Q`/`r`. Point form: `R = a Q + b G` for small `a, b`,
where `R` is either of the two points with `x = r`; this is
checkable *without* knowing `k` or `d`, by point arithmetic
alone. This is the purest "Bitcoin's curve" family.

**R3. `k` named by residues (CRT).** Board indices (or
exception indices, positions, geometry quanta) give
`k ≡ a_i (mod m_i)` for public moduli `m_i` (the indices
themselves, primes near them, pair `k`-positions, …); CRT
reconstructs `k` once `Π m_i > n`. 124 residues are ~10×
redundant: mirror pairs then act as consistency checks —
exactly the checksum flavour Experiment #4 is testing, and
CRT is textbook modular arithmetic + basic CS, ~4 ms.
Distinct from every dead family (no bit concatenation, no
rank, no orientation bits). Spec must fix `(a_i, m_i)`
extraction and the subset/order rule in advance; using all
124 residues with a stated consistency test is the cleanest
form, since subset choice is where overfitting enters.

**R4. `k` named by polynomial evaluation.** Board values as
coefficients, `k = Σ a_i x^i mod n` at a public point
`x ∈ {s, r, z, 2, 2048, …}`, or board values as evaluation
points of a low-degree polynomial whose constant term /
value at 0 is `k` (Shamir-style; redundancy = error
correction). Horner evaluation is 4 ms. Note Experiment
#3's mixed-radix Horner (base 4096, digit `2·idx+ori`) is
dead; evaluation at a *public scalar point* is a different
family and must be spec'd as such, not smuggled in as a
variant of the dead one.

**R5. `k` is the solution of a public linear system.**
Board bits/indices define a matrix over GF(2) or mod `n`;
`k`'s bits are the unique solution, mirror structure =
parity-check rows. Redundancy is then literally a code.
Basic CS (Gaussian elimination), 4 ms. Spec must fix matrix
construction; "some matrix exists" is vacuous (any `k` is
the solution of some system), so only constructions with
no free parameters count.

**R6. `k` is a structured integer.** Sparse (`2^a ± 2^b ±
…`), smooth (product of small primes / primorial /
factorial), patterned decimal/hex, `π`/`e` digits, date/
timestamp, `n - small`, `p - small`, etc. Each sub-family
is finite only with stated bounds; unbounded "structured"
is not a hypothesis. Kangaroo rejection and 4 ms bound any
search component to ≲10^4 candidates. Note: if `k` were
small (< 2^40) the puzzle would likely already be solved by
range search; structured-but-large is the live version.

**R7. `s`'s bytes/factors are the selector, board is the
table.** 9 bytes (or the factors `1861, 65099, …`) index
into board-derived values: e.g. byte `b_i` selects pair
`b_i`, and selected indices combine by a stated operation
(product mod `n`, CRT, polynomial). This is the
community sel9 shape but with the combination rule — the
part never established — required in the spec, and with
`k`-only checking per Section 2. Without a pre-registered
combination rule this family is a pattern-mining licence
and must not be run.

**R8. Multi-layer / combined-artifact extraction.**
Message statistics (word lengths, swapped-phrase positions,
character counts) supply coefficients/exponents; board
supplies residues/table; `s` supplies modulus/selector.
Mathematically this is R1/R3/R4 with inputs from two
artifacts; it inherits their spec requirements plus one
more: the artifact-to-role assignment must be fixed before
testing, since permutations of roles multiply family size.

**R9. `k` generated by a short program from a public seed**
(linear recurrency / LFSR over mod `n` or GF(2) seeded by
`s` or `z`, output taken as `k`). Distinct from the dead
family (which tested whether *board indices* are PRNG
output). "Basic computer science" fits; but seed+generator
space is large and mostly arbitrary — only generators with
canonical parameters (named LCG constants, xorshift
shifts) and canonical seeds (`s`, `z`, `r`) are admissible,
enumerated in advance.

**R10. Board is pure verifier; `k` is named entirely by
message+signature.** R1/R2/R6 with no board input at all,
board serving as integrity check on the transcription/
derivation. This is Track A's null-companion and must be
run as an explicit family, not assumed: if a board-free
family hits, board-as-checksum is confirmed in the strong
sense; if all board-free families miss and a board-using
family hits, the board carries secret information.

Explicitly **not** live: `d`-side structure (Section 2),
small-`k` range search (Kangaroo rejected, 4 ms), hash
preimage / grinding (no hashing, infeasible), partial-bit
hidden-number lattice attacks (no partial-bit source is
established; revisit only if a track produces one).

## 4. Verification design: false positives and negative controls

Candidate discovery and verification are separate stages.
A candidate `k` (resp. `d`) from any family above is
accepted iff **both**:

```
x(k G) = r        and        d G = Q_published,
d := r^-1 (s k - z) mod n
```

The second is implied by the first plus seat-116 `z` and
signature validity (Lean: uniqueness), but is checked
anyway as an independent-implementation guard. Symmetrically
a `d`-candidate (only from R2-style relations) must satisfy
`d G = Q` and then `x(k G) = r` for derived `k`.

False-positive rates per candidate: check-`d` ≈ `2^-256`,
check-`k` ≈ `2^-255` (preimages `k, n-k`). Even `10^12`
candidates give expected false hits `~10^-65`. **A hit is
conclusive regardless of family size**; family size instead
governs how much *pattern* evidence (near-misses, partial
matches, "interesting" statistics) is worth — namely
nothing, unless pre-registered with a stated null. MISS of
an enumerated family refutes exactly that family.

Negative controls, required before any family run is
believed:

1. **Harness control:** `verify.c` selftest (2G KAT,
   `check(1)` miss, `check(0)` invalid) green in the same
   CI run as the family.
2. **Perturbation control:** each family run also checks a
   stated number of perturbed candidates (`k+1`, byte-flipped
   `k`, wrong-pos-189-reading variant where board input is
   used). All must MISS; a perturbed HIT means harness or
   family bug, not a solution. (A genuine `k` perturbed
   cannot hit except with prob. `2^-255`.)
3. **Wrong-target control:** same candidate stream checked
   against a mutated `r'`/`Q'` (one bit flipped) must give
   0 hits, proving the harness is not trivially accepting.
4. **Count control:** generated / unique / checked counts
   printed and reconciled with the spec's enumerated family
   size before interpreting MISS. (Experiment #3 H2 log
   showed 201 generated where 402 were spec'd across two
   pos-189 readings — exactly the discrepancy this control
   exists to catch and explain.)
5. **Pos-189 control:** board-using families state which
   reading (red 144 / pink 145) they use, or run both as
   separately counted sub-families. A hit under exactly one
   reading also resolves the gate; a hit under a reading
   the family did not declare is not a hit, it is a new
   hypothesis.
6. **No-echo control:** candidate scalars never printed,
   committed, or logged; HIT reported as family label only.
   On HIT, derivation is re-run from the original image/
   post by an independent implementation before any payout
   step; the scalar itself stays out of artifacts.

## 5. Recommendations to parent

1. Target `k` only (Section 2); drop `d`-side readings from
   new families, keep `dG = Q` as confirmation.
2. Priority order for spec-writing: R2 point relations
   (cheapest, parameter-light, pure curve), R1 rational
   functions (named skill), R3 CRT residues (explains
   redundancy + mirror-as-checksum), R10 board-free null,
   then R4/R5/R7/R8/R9 with strict enumeration.
3. Re-verify `s` factorisation in CI (C, trial division +
   Pollard rho) before any R7 use; treat factors as
   unregistered data until then.
4. Every family: spec file committed before/with code,
   family size stated, negative controls 1–6 wired in.
