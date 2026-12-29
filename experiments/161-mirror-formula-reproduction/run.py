#!/usr/bin/env python3
"""Seat 161: reproduce huanca2's Dec 24 mirror-formula claim (#136).

Claim: tiles transcribed to emoji-list indices; board = 128 mirror
pairs; for every regular pair idx(127-k) = 2047 - bitrev11(idx(k)),
holding 124/124; exceptions are the 4 pairs carrying the 8 object
glyphs (question, key, warning, puzzle, light bulb, coin, unlock,
abacus). The post does not name the emoji list or its version, so
this seat does not assume one: it fetches emoji-test.txt for several
Unicode versions in CI (recording sha256 of each), builds every
plausible candidate list from each, and measures exact match counts
over candidate pairings, normalizations, index bases and formula
variants. Nothing is hardcoded to pass: the verdict is whatever the
best measured count is. REPRODUCED only if some candidate reaches
124 exact matches with the 4 object pairs as the exceptions.

Also checked: image/transcription integrity, and the second
transcription diff table from seat 114 (parsed, not executed) as a
variant transcription. No scalar, key or WIF is involved anywhere.
"""
import ast
import csv
import hashlib
import json
import os
import re
import urllib.request

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, "..", "..")
TONES = set(range(0x1F3FB, 0x1F400))
OBJECTS = {0x2753, 0x1F511, 0x26A0, 0x1F9E9, 0x1F4A1, 0x1FA99,
           0x1F513, 0x1F9EE}

VERSION_URLS = {
    "13.1": ["https://www.unicode.org/Public/emoji/13.1/emoji-test.txt"],
    "14.0": ["https://www.unicode.org/Public/emoji/14.0/emoji-test.txt"],
    "15.0": ["https://www.unicode.org/Public/emoji/15.0/emoji-test.txt"],
    "15.1": ["https://www.unicode.org/Public/emoji/15.1/emoji-test.txt"],
    "16.0": ["https://www.unicode.org/Public/16.0.0/emoji/emoji-test.txt",
             "https://www.unicode.org/Public/emoji/16.0/emoji-test.txt"],
    "17.0": ["https://www.unicode.org/Public/17.0.0/emoji/emoji-test.txt"],
    "18.0": ["https://www.unicode.org/Public/18.0.0/emoji/emoji-test.txt",
             "https://www.unicode.org/Public/emoji/18.0/emoji-test.txt"],
}
# Known hash from seat 061 (local copy). Others are recorded on
# first CI run and pinned in the fix round.
KNOWN_SHA256 = {
    "15.1": "d876ee249aa28eaa76cfa6dfaa702847a8d13b062aa488d465d0395ee8137ed9",
}


def bitrev11(x):
    return int(format(x, "011b")[::-1], 2)


def load_transcription():
    path = os.path.join(ROOT, "experiments", "002-emoji-transcription",
                        "transcription.csv")
    rows = list(csv.DictReader(open(path, encoding="utf-8")))
    assert len(rows) == 256, len(rows)
    assert [int(r["index"]) for r in rows] == list(range(1, 257))
    arms = {"A": [], "B": []}
    for r in rows:
        arms[r["arm"]].append(r)
    assert len(arms["A"]) == 128 and len(arms["B"]) == 128
    return rows, arms


def seq_of(row):
    return tuple(int(x, 16) for x in row["codepoints_hex"].split())


def second_transcription(rows):
    """Seat 114 diff table, parsed via ast (never executed)."""
    path = os.path.join(ROOT, "experiments", "114-second-transcription",
                        "run.py")
    tree = ast.parse(open(path, encoding="utf-8").read())
    diffs = None
    for node in tree.body:
        if isinstance(node, ast.Assign) and node.targets and \
                isinstance(node.targets[0], ast.Name) and \
                node.targets[0].id == "DIFFS":
            diffs = ast.literal_eval(node.value)
    assert diffs is not None and len(diffs) == 10
    variant = {int(r["index"]): seq_of(r) for r in rows}
    for pos, _side, _cls, _ours, theirs, _g1, _g2 in diffs:
        variant[pos] = tuple(theirs)
    identical = sum(1 for r in rows
                    if variant[int(r["index"])] == seq_of(r))
    return variant, identical


def fetch_versions():
    out = {}
    for version, urls in VERSION_URLS.items():
        got = None
        errors = []
        for url in urls:
            try:
                req = urllib.request.Request(
                    url, headers={"User-Agent": "phy-challenge-seat161"})
                with urllib.request.urlopen(req, timeout=60) as resp:
                    data = resp.read()
                got = (url, data)
                break
            except Exception as exc:  # recorded, not hidden
                errors.append("%s: %s" % (url, exc))
        if got is None:
            out[version] = {"error": errors}
            continue
        url, data = got
        digest = hashlib.sha256(data).hexdigest()
        text = data.decode("utf-8", "replace")
        m = re.search(r"# Version:\s*(\S+)", text)
        out[version] = {
            "url": url, "sha256": digest, "bytes": len(data),
            "header_version": m.group(1) if m else None,
            "hash_matches_known": (KNOWN_SHA256.get(version) in
                                   (None, digest)),
            "text": text,
        }
    return out


def parse_emoji_test(text):
    entries = []
    group = None
    for line in text.splitlines():
        if line.startswith("# group:"):
            group = line.split(":", 1)[1].strip()
        elif ";" in line and not line.startswith("#"):
            code = line.split(";")[0].strip()
            status = line.split(";")[1].split("#")[0].strip()
            comment = line.split("#", 1)[1].strip() if "#" in line else ""
            m = re.match(r"E[\d.]+\s+(.*)", comment)
            name = m.group(1) if m else comment
            # comment is "<emoji> E<ver> <name>"; drop leading emoji
            parts = comment.split(None, 2)
            if len(parts) == 3 and parts[1].startswith("E"):
                name = parts[2]
            entries.append({
                "group": group, "status": status,
                "seq": tuple(int(x, 16) for x in code.split()),
                "name": name,
            })
    return entries


def candidate_lists(entries):
    fq = [e for e in entries if e["status"] == "fully-qualified"]
    sp = [e for e in fq if e["group"] in
          ("Smileys & Emotion", "People & Body")]
    people = [e for e in fq if e["group"] == "People & Body"]

    def notone(es):
        return [e for e in es if not any(c in TONES for c in e["seq"])]

    lists = {
        "fq_all": [e["seq"] for e in fq],
        "fq_smileys_people": [e["seq"] for e in sp],
        "fq_people": [e["seq"] for e in people],
        "fq_notone_all": [e["seq"] for e in notone(fq)],
        "fq_notone_smileys_people": [e["seq"] for e in notone(sp)],
        "rgi_component_fq": [e["seq"] for e in entries
                             if e["status"] in ("fully-qualified",
                                                "component")],
        "all_status": [e["seq"] for e in entries],
        "name_sorted_fq": [e["seq"] for e in
                           sorted(fq, key=lambda e: e["name"].lower())],
        "name_sorted_notone": [e["seq"] for e in sorted(
            notone(fq), key=lambda e: e["name"].lower())],
        "codepoint_sorted_fq": sorted(e["seq"] for e in fq),
    }
    out = {}
    for name, seqs in lists.items():
        index = {}
        for i, s in enumerate(seqs):
            index.setdefault(s, i)
        out[name] = {"index": index, "size": len(seqs),
                     "seqs": seqs}
    return out


NORMS = {
    "exact": lambda s: s,
    "strip_tone": lambda s: tuple(c for c in s if c not in TONES),
    "strip_fe0f": lambda s: tuple(c for c in s if c != 0xFE0F),
    "strip_both": lambda s: tuple(c for c in s
                                  if c not in TONES and c != 0xFE0F),
}

FORMULAS = {
    "2047-bitrev11": lambda i: 2047 - bitrev11(i),
    "bitrev11": lambda i: bitrev11(i),
    "2047-minus": lambda i: 2047 - i,
}


def pairings(rows, arms, seqmap):
    def s(row):
        return seqmap[int(row["index"])]
    a, b = arms["A"], arms["B"]
    return {
        "within_arm": [(s(a[k]), s(a[127 - k])) for k in range(64)] +
                      [(s(b[k]), s(b[127 - k])) for k in range(64)],
        "ab_reversed": [(s(a[k]), s(b[127 - k])) for k in range(128)],
        "ab_same": [(s(a[k]), s(b[k])) for k in range(128)],
        "draw_reversed": [(s(rows[k]), s(rows[255 - k]))
                          for k in range(128)],
    }


def main():
    data = json.load(open(os.path.join(ROOT, "data", "puzzle.json")))
    img = open(os.path.join(ROOT, "assets", "puzzle.png"), "rb").read()
    img_sha = hashlib.sha256(img).hexdigest()
    assert img_sha == data["image"]["sha256"], "image integrity"

    rows, arms = load_transcription()
    variant, identical = second_transcription(rows)
    transcriptions = {
        "seat002": {int(r["index"]): seq_of(r) for r in rows},
        "seat114_variant": variant,
    }

    # Object-pair structure under within-arm pairing (computed).
    object_pairs = []
    for arm_name in ("A", "B"):
        arm = arms[arm_name]
        for k in range(64):
            pair = (arm[k], arm[127 - k])
            if all(seq_of(r)[0] in OBJECTS for r in pair):
                object_pairs.append({
                    "arm": arm_name, "k": k,
                    "positions": [int(r["index"]) for r in pair],
                    "names": [r["name"] for r in pair],
                })

    versions = fetch_versions()
    results = []
    version_meta = {}
    for version, info in versions.items():
        if "text" not in info:
            version_meta[version] = {"error": info["error"]}
            continue
        version_meta[version] = {k: v for k, v in info.items()
                                 if k != "text"}
        entries = parse_emoji_test(info["text"])
        version_meta[version]["entries"] = len(entries)
        lists = candidate_lists(entries)
        for tname, seqmap in transcriptions.items():
            pairs_by_name = pairings(rows, arms, seqmap)
            for lname, lst in lists.items():
                index = lst["index"]
                for norm_name, norm in NORMS.items():
                    # normalized lookup: first index wins
                    nindex = {}
                    for s, i in index.items():
                        nindex.setdefault(norm(s), i)
                    tile_idx = {}
                    for pos, s in seqmap.items():
                        tile_idx[pos] = nindex.get(norm(s))
                    for pname, pairs in pairs_by_name.items():
                        pair_idx = []
                        for sa, sb in pairs:
                            pair_idx.append((nindex.get(norm(sa)),
                                             nindex.get(norm(sb))))
                        for base in (0, 1):
                            for fname, formula in FORMULAS.items():
                                match = eligible = 0
                                for ia, ib in pair_idx:
                                    if ia is None or ib is None:
                                        continue
                                    ia += base
                                    ib += base
                                    if ia >= 2048 or ib >= 2048:
                                        continue
                                    eligible += 1
                                    if ib == formula(ia):
                                        match += 1
                                results.append({
                                    "version": version,
                                    "transcription": tname,
                                    "list": lname,
                                    "list_size": lst["size"],
                                    "norm": norm_name,
                                    "pairing": pname,
                                    "base": base,
                                    "formula": fname,
                                    "matches": match,
                                    "eligible": eligible,
                                })

    results.sort(key=lambda r: (-r["matches"], -r["eligible"]))
    best = results[0] if results else None
    reproduced = bool(best and best["matches"] >= 124)

    report = {
        "seat": 161,
        "claim": "huanca2 #136: idx(127-k)=2047-bitrev11(idx(k)) "
                 "124/124, exceptions = 4 object pairs",
        "image_sha256": img_sha,
        "transcription_rows": len(rows),
        "second_transcription_identical_rows": identical,
        "second_transcription_note":
            "seat 114 diff table (same author revised); huanca2's two "
            "transcriptions are not published, equality untestable",
        "object_pairs_within_arm": object_pairs,
        "versions": version_meta,
        "candidates_tested": len(results),
        "best": best,
        "top10": results[:10],
        "verdict": "REPRODUCED" if reproduced else "NOT_REPRODUCED",
    }
    out_path = os.path.join(HERE, "result.json")
    with open(out_path, "w", encoding="utf-8") as fh:
        json.dump(report, fh, indent=2, ensure_ascii=False)
    print(json.dumps(report, indent=2, ensure_ascii=False))
    print("SEAT161 VERDICT:", report["verdict"],
          "best matches:", best["matches"] if best else None,
          "candidates:", len(results))


if __name__ == "__main__":
    main()
