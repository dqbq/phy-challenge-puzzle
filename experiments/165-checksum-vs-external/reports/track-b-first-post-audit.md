# Experiment #4 Track B — First-post data audit

Status: spec written before instrument; C instrument `trackb.c`
written, **not run locally** (CI-only). No candidates generated,
no dead family rerun, no key/WIF. Labels: [PROVEN] repo CI /
fetched 2026-12-29, [CLAIM] author/community, [INFERENCE].

## Specification (frozen before test)

Question: what data does the first post actually contain, which
parts are already fully accounted for, and which remain loose
ends under the author's "no loose ends, no hashing" constraint
(treated as constraint, not proof)?

Inventory every first-post element; assign each a proven role,
a claimed role, or "unaccounted". Measure, in C with negative
controls: (1) PNG container census (chunks, ancillary, filters,
IDAT count/sizes); (2) pixel census (alpha values, grey vs
colour pixels, distinct colours capped, per-channel LSB ones
fraction) vs shuffled-pixel control; (3) signed-text census
(bytes, words, lines, separator length, digit runs) vs
word-shuffled control; (4) signature structure (header, r, s
zero/significant bytes, s byte parity). No scalar candidates,
no oracle checks in this track — discovery and verification
stay separate stages. A measurement is a finding only if it
deviates from its control beyond the pre-stated expectation;
otherwise it is inventory, not signal.

## First post, verified 2026-12-29

TalkSearch archive #1, kTimesG, 2026-06-05 19:15 UTC, merited
+12. Exactly three artifacts, in order: code block (signed
text), code block (compact signature), image
(talkimg 2026/06/05). A 2026-07-30 edit note (BACKSPACE cat,
missing "J") is **not** original data. The signature as now
displayed still lacks the base64 padding `=`; the corrected
form in repo data adds it. Original post lacked the leading
`J` (author-confirmed incident).

## Inventory and roles

| Element | Role | Status |
|---|---|---|
| Signed text code block | defines z exactly (seat 116: 4 blank-line joins, single LF after "online", no trailing newline) | [PROVEN] |
| Whitepaper swaps: modular values / fractional reserve / prevent private key recovery / spacestamps…measuring / phylo-based proof-of-equivalence / chain serves the chain / minimal structure | thematic clues (modular arithmetic, measurement, equivalence=mirror) | [INFERENCE], consistent with seats 161–162 |
| Separator `=================` (17 `=`) | unaccounted; part of signed text | loose end |
| Headline line "The kTimesG 2026/06/05 Bitcoin has worst weekly fall since 2022" + blank line + "looks bad…no loose ends, no hashing." | part of signed text; date/grammar unaccounted | loose end |
| Signature header 39 | BIP137 P2WPKH, recid 0, compressed | [PROVEN] |
| r (32 bytes, full size) | x(k·G) verifier for any nonce candidate | [PROVEN] |
| s = 23 zero bytes + 9 significant bytes `5b890b292ba1abd9b1`, all 9 odd, s < 2^71 | constructed backwards; selector/marker claim unconfirmed | [PROVEN structure] |
| Image 2048×2048 RGBA PNG, sha256 pinned in data/puzzle.json | 256 grey emoji spiral + gold coin; mirror structure seats 161–162 | [PROVEN] |
| PNG container: IHDR + 412 IDAT + IEND, no ancillary chunks, every scanline filter Up | no metadata channel; forced-filter writer | [PROVEN seat 069/158] |
| Gold coin, exception glyphs ❓🔑⚠️🧩💡🪙🔓🧮, pos189 heart | thematic markers / unresolved | loose ends |

## Mathematical distinction (user-directed, restated)

s small does **not** imply k small or 71-bit: s = k⁻¹(z+rd) mod n.
Construction-order inference [INFERENCE]: choosing d and small
s first forces k=(z+rd)/s, whose x(k·G) would not equal a
pre-chosen r; choosing k first gives r=x(k·G), then small s can
be imposed and d=(sk−z)/r derived. So the natural construction
is **k primary, d derived, pubkey/address downstream** — the
nonce representation is the primary secret, wherever it lives
(board, external, or combined). This track does not assume k
is 256-bit, small, or board-derived.

## Deterministic message–image relationships

Proven: z (message) + r,s (signature) + any k ⇒ d; board mirror
formula (Emoji 17.0 indices) is message-independent. Not proven:
any deterministic map from text features (swaps, separator,
headline, digits) to board parameters (124 orbits, exception
positions k={18,23,44,47}, arm choice). `trackb.c` censuses
both sides with shuffled controls so a future claimed relation
must beat its control, not just exist. Dead families (direct/
permutation/orientation index encodings, sel9, s/H byte maps,
grey/name channels) are not rerun.

## Negative controls (in instrument)

Pixel LSB ones-fraction vs deterministically shuffled pixels;
text word-length sequence vs shuffled words; s-byte parity
reported against 1/512 all-odd chance explicitly as inventory,
not signal, since s was constructed.

## Verdict so far

First post contains no fourth artifact and no metadata channel.
Accounted: z, r-as-verifier, s structure, board structure.
Unaccounted loose ends: 17-`=` separator, headline/date line,
coin, exception glyphs, pos189. Under "no loose ends" these
are where Track A/C should look; under scepticism they are
flavour. CI run of trackb.c will pin the census numbers.
