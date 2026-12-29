# Exp8 Layer A — Spatial coordinate (spec frozen before CI)

## Prior evidence (not new)
- Seat 016: sqrt phyllotaxis, winding sign −1, 240/256 cells
  covered, Spearman(n,radius)=0.9978; in-out draw order proven.
  Fitted constants never published; no centroid CSV committed.
- Seat 169: coin colour centroid (1023.5,1030.1), bbox
  [939,950,1108,1115] — essentially image centre (1024,1024),
  offset (−0.5,+6.1) px. Coin-as-origin is therefore nearly
  indistinguishable from image-centre-as-origin; any claim must
  beat centre-origin too, not just shuffled control.
- Seat 004: geometry offers two fractional orderings (φ and
  reverse); 256 is a byte count, not Fibonacci.

## Frozen spec
Origin = measured coin centroid (recomputed in instrument).
Model: r_i = c·√(i+1), θ_i = θ0 + i·α, i=0..255 (draw order,
arm A odd positions / B even per transcription).
Score: mean foreground (grey, alpha>0, max<245, coin excluded)
pixels in 28×28 boxes at predicted centres; covered = boxes
with >20 fg px. Grid: c ∈ [48,68] step 0.5, θ0 ∈ [0,360) step 1,
maximised per α (same freedom for control — no favour).
Families: α = −golden (137.507764°), +golden, −98/256 turn
(rational modular step), α scan [−140,−135] step 0.25, and
100 deterministic shuffled α ∈ ±(90,180) (LCG seed 12345).

## Falsification (frozen)
Spatial branch survives iff −golden score > shuffled max AND
> 1.2× shuffled mean. Otherwise branch closed. A peak in the
α scan away from −golden by >0.5° with higher score would
refute golden specifically (rational/other step instead).
Index-order reconstruction claim requires covered ≥240/256
(seat016 level) at coin origin; below that, spatial order is
not independently reconstructible at this resolution.

## Interpretation limits
- Surviving = spatial layer is real phyllotaxis anchored at
  coin/centre. It does NOT show coin is a seed, nor any scalar.
- 129 pivot: exception draw positions sum to 258 pairwise —
  spatial check is whether exception cells' radii/angles show
  centre symmetry; positions 38..220 are mid-board, radii
  ∝√i, so pair radius ratio √(220/38)≈2.4 — not spatial
  reflection. 129 is index-space, not image-space (seat162:
  partner min-angle mean 89.4°). Layer A predicts no spatial
  129 signature; finding none closes that reading only.
- No candidate enumeration in this layer.

## Verdict
Pending CI (layera.c, -lm -lz). Prior seat016 result predicts
SPATIAL_GOLDEN_SURVIVES; if so, new information is only the
coin-origin anchoring + α-scan peak location, not phyllotaxis
itself (already proven).
