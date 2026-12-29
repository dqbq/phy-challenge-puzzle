# Seat 172 — Spatial blinded confirmation protocol

Frozen from seat 171: -golden score 325.07, scan peak
-137.50, coin centroid (1023.5,1030.1), scoring = foreground
density in 28px boxes at r=c*sqrt(i+1), theta=theta0+i*alpha.

**No untouched holdout exists.** Same single image; splitting
it now would not be independent confirmation and is not
claimed as such. This protocol only prices in selection:
seat171 controls did not receive the alpha-scan selection
that produced the -137.50 peak.

Instrument `confirm.c` (CI only, not run locally):
- Frozen-parameter score at c=56, theta0=196 for -golden
  and -137.50, no refit.
- Observed scan-best over -140..-135 step 0.25 with
  best_over c/theta0 (identical to seat171).
- 24 shuffled base alphas (deterministic LCG, |alpha| in
  90..180, alternating sign), EACH given identical scan
  selection base-2.5..base+2.5 step 0.25 + best_over.
- Empirical p = (controls >= observed + 1)/(24+1);
  resolution floor 0.04.
- Frozen verdict: p<=0.05 => SPATIAL_STRUCTURE_CONFIRMED,
  else SPATIAL_NOT_CONFIRMED.

Verdict scope: spatial structure only. No nonce, private
key, or cryptographic claim; success does not authorize
candidate enumeration. Coverage limit stands: 184/256 in
seat171, so anchoring support, not index reconstruction.
Independent glyph-coordinate measurement by blinded
reviewers remains a separate human/parent gate.
