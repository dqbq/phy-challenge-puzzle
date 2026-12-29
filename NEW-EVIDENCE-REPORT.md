# Phy Challenge — New Evidence Report (2026-12-29)

Phase 1 only: post recovery + report. No agent batch launched, no new
experiment run, nothing pushed. Source: TalkSearch archive of Bitcointalk
topic 5584952 (141 posts), read 2026-12-29. Post numbers below are thread
reply numbers (#1 = OP).

## Correction to the 2026-12-29 morning audit

The morning audit said the mirror formula, the Dec 24 analysis and the
Dec 28 creator comment had no source. That was wrong — it relied on a
stale search index (board crawl stopped at Dec 20). The full archive
shows all three are real posts. The formula's `idx` is an **emoji-list
index**, not a codepoint, which is why the codepoint check failed.

## Timeline, Dec 2026 (context posts included)

| # | Date (UTC) | Author | Substance |
|---|-----------|--------|-----------|
| 113 | Nov 25 | nightmare9699 | Claims clean 124/124 pair tone recovery without grayscale matching; "U18.0 comment clicked". Asks: equivalence only fixes image, or carries final scalar? |
| 115 | Dec 2 | lembang | Exact colour tones mismatch SecretAdmirere list at 184/256; cannot map positions to draw order. |
| 116 | Dec 4 | SecretAdmirere | Colours updated by script, ~99% correct (ninja unsure); ordering guess: phylo 180° pairs, nose/judge antipodal; his draw code reproduced picture 1:1. |
| 117 | Dec 4 | lembang | 180° pairing verified against image coordinates: 128/128 pairs, median deviation < 1°. Draw order matches numbered overlay. Asks for updated colour CSV; asks nightmare9699 for 124/124 method. |
| 118 | Dec 4 | SecretAdmirere | Posts GitHub upload (Final_Emoji_Identified.csv, 8 overlays, scripts). NOTE: Dec 4, not Dec 20. |
| 119 | Dec 6 | Shape211 | "This 👆 is the hint. Distance from 👆 to BTC = 11 = 2**11 = 2048." (Claim, unconfirmed.) |
| 120 | Dec 7 | Namazian_Mahmoud | Nine-emoji ordering claim, no method shown. |
| 121 | Dec 12 | Mitokashi | "if the image is repaird 100% accurate .. what's next ?" |
| 122 | Dec 13 | projectACI | "How you repaird it?" — unanswered in thread. |
| 123 | Dec 15 14:43 | Mitokashi | **Verified Deterministic Facts Summary**, locked behind switchboard image (talkimg au5CUJ.png, 7 wires, 24 words, scrypt decryptor in post). Merited **+3 by kTimesG**. |
| 124 | Dec 15 20:24 | kTimesG | "Pretty close until the LLM seems to have chewed some magic mushrooms… Hopefully whoever solves this manages to explain it in a few simple steps, not 17 million lines of Lean garbage." |
| 125 | Dec 17 12:26 | huanca2 | Mirror counting: if mirror makes outer half (k=64..127) deducible, free data = 124 symbols; 256-bit scalar needs ≥2.06 bits/symbol; 1 bit/emoji = 124 bits, not enough. Per-emoji datum > 1 bit, or outer half not redundant? |
| 126 | Dec 17 16:29 | tperkara | Same counting question, third option: signature carries structure, image only pins remainder; 124 symbols at 1–2 bits could suffice. Asks kTimesG directly. (Text near-identical to #128 — possible alt/AI duplicate; treat identities with caution.) |
| 127 | Dec 17 22:33 | uhdqad | Reposts the same switchboard summary + decryptor; "I arrived at the exact same conclusion today…" |
| 128 | Dec 18 00:31 | huanca2 | Repeats #126 text, adds: identification locked with internal consistency check, geometry sub-pixel, dead ends mapped with planted-answer validation; offers private note comparison. |
| 129 | Dec 19 22:48 | Ezkurdim | Three questions: radial ordering of the **64 Klein-4 squares**; information per emoji / pair / square; board independently decodable or only with signed message? No direct answer in thread. |
| 130 | Dec 20 16:43 | kTimesG | Image + ⁉️ only. |
| 131 | Dec 20 18:03 | uhdqad | Equinox/solstice dates (Jun 21, Sep 23, Dec 20/21) — role or coincidence? |
| 132 | Dec 20 20:04 | kTimesG | "Everything required to solve the puzzle and move the funds is in the first post. Hints are optional, not recovery steps. I think you guys are at around 70%. I'm still amazed on how no one noticed the obvious weird thing in the picture." |
| 133 | Dec 21 | uhdqad | Guesses: coin under a nose ("right under our noses"), coin's extra vertical bars, happy faces top / sad-angry bottom. |
| 134 | Dec 21 | huanca2 | "The Santa Claus reference is pretty funny, there are a few other good ones too." |
| 135 | Dec 23 | Liquid_One | Vogel spiral; tones maybe 1 bit; possible author confirmation bias. |
| 136 | Dec 24 17:56 | huanca2 | **Mirror formula post** (below). Two yes/no questions to author; no answer yet in thread. |
| 137 | Dec 28 07:57 | aramejan | Asks author to re-verify solvability from public artifacts only; lists community progress (J, signature, z, Q, address, 9 s-bytes/emojis, point 031dffd7…080f). |
| 138 | Dec 28 12:35 | kTimesG | Reiterates: puzzle solvable, key findable in < 5 ms, everything in first post, no secret tweaks, get down to basics. (Post also contains text addressed to non-human readers; not reproduced here.) |
| 139 | Dec 28 | NotSmartEnough | Asks required skills / reveal by Jan 1. |
| 140 | Dec 29 00:18 | kTimesG | Skills: "Modular arithmetic, Bitcoin's curve, and basic computer science." |
| 141 | Dec 29 03:38 | uhdqad | No reveal needed; still working on it properly. |

Prize: 800,000 sats still on bc1qrpn28qa82uyjg37dvsz3w7wpm3kpdea957nm9p,
checked Dec 28 (writteninbitcoin node check). Unsolved.

## The Dec 24 mirror claim (#136, huanca2) — the real new lead

- 256 tiles transcribed to **emoji-list indices**, independently by two
  people, agreeing on all 256.
- Board = 128 mirror pairs, one per arm. For every regular pair:
  `idx(127-k) = 2047 - bitrev11(idx(k))`, holding **124/124**.
- Exceptions: the 4 pairs carrying the 8 object glyphs
  ❓ 🔑 ⚠️ 🧩 💡 🪙 🔓 🧮. No renumbering fixes them: offsets −64..+2048
  checked in 11 and 12 bits, plain and complemented, plus constant pair
  sum; the ⚠️/💡 pair satisfies none for any offset on its own.
- Questions to author (unanswered): would answer change if the 8 objects
  were different glyphs? If emoji list came from a different Unicode
  version (all indices shift)?

Status: **community claim, not yet reproduced by us.** Which emoji list
(exact file/version/order) is not named in the post. Reproducing it is
experiment #1 of any resumed batch — with the list pinned, in CI.

Why it matters: if true, transcription is effectively locked (two
independent transcriptions + a 124/124 algebraic consistency check),
the outer half is redundant, free data is 124 symbols, and the 8 objects
carry the non-redundant information. That re-aims everything: our
150 agents largely worked without this structure. It also fits
nightmare9699's 124/124 pair tone recovery (#113) and the author's
"around 70%" (#132) and "obvious weird thing in the picture".

## Switchboard summary (#123/#127) — human gate

- Mitokashi's summary is scrypt-locked; key = 7 words traced from the
  switchboard image (24 words, 7 sockets), decryptor printed in post.
- kTimesG merited it +3, then said "pretty close until the LLM…"
  (#124) — i.e. the summary is mostly right, with a wrong tail.
- Per user rule: wire trace is a human verification step. No agent
  guess will be treated as the key; the summary content stays
  UNRECOVERED until the user traces it or approves another route.
- Image: https://www.talkimg.com/images/2026/12/15/au5CUJ.png

## What this changes for Batch 16 (preparation only, not launched)

Priority order, new evidence first; dead hypotheses stay dead
(registry in ANALYSIS.md / seat 149):

1. Reproduce #136: pin the emoji list (Unicode emoji-test.txt version
   candidates), verify 124/124 + 4 exception pairs in CI. This is the
   transcription-truth gate.
2. 8-object analysis: positions/pairs/indices of the exception pairs;
   what scalar data can 4 pairs carry?
3. Counting: 124 free symbols — bits/symbol needed vs signature
   structure already known (exact z, s 71 bits, sel9 point H).
4. Klein-4 squares (#129): 64 squares = 2 arms × mirror × ? — define
   and test radial ordering.
5. Tone recovery 124/124 (#113) reproduction; U18.0 comment meaning.
6. Switchboard summary integration — only after human trace.
7. Author questions: huanca2's two yes/no (#136) + our Q10b/Q11 pack;
   posting is user's call.

Rules carried forward (user, 2026-12-29): no crypto conclusion from
unverified transcription; no rerunning failed hypotheses; no private
key/WIF in any commit, artifact or public log; candidate ≠ solution
without signature + public-key verification; reproducible derivation
before any 4 ms claim. CI-only execution.
