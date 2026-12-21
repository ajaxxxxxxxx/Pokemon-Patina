#!/usr/bin/env python3
"""Read-only upstream reconciliation evidence; never apply patches to Patina."""
import collections
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
BASE = "79dd436920845ebc145577649de624f65298c209"
MASTER = "8a4b07c325b9dc50dd57be04c857c779db2e5ea8"
UPCOMING = "b53cd9fafbce919ca5d46471bc2310e08d78f407"
PATINA = "7c89a66ef2f3ed7ba7f47dfcc9c4363764367dda"

def git(*args, data=None, env=None, check=True):
    return subprocess.run(["git", "-C", str(ROOT), *args], input=data,
                          stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                          env=env, check=check)

def out(*args):
    return git(*args).stdout

def tree(ref):
    result = {}
    for entry in out("ls-tree", "-r", "-z", ref).split(b"\0"):
        if entry:
            meta, path = entry.split(b"\t", 1)
            mode, kind, sha = meta.decode().split()
            result[os.fsdecode(path)] = (mode, kind, sha)
    return result

def check_patch(patch, env, reverse=False):
    if not patch:
        return {"ok": None, "diagnostic": "empty patch"}
    args = ["apply", "--cached", "--check", "--binary", "--whitespace=nowarn"]
    if reverse:
        args.append("--reverse")
    p = git(*args, data=patch, env=env, check=False)
    return {"ok": p.returncode == 0,
            "diagnostic": p.stderr.decode(errors="replace")}

def changed(parent, sha):
    return [os.fsdecode(p) for p in out("diff", "--no-renames", "--name-only",
                                         "-z", parent, sha).split(b"\0") if p]

def main():
    output = ROOT / "upstream-audit-results"
    output.mkdir(exist_ok=True)
    ledger = (ROOT / "design-notes/upstream-compatibility-ledger.md").read_text()
    rows = re.findall(r"^\| (\d+) \| \[[^\]]+\]\(https://github.com/rh-hideout/pokeemerald-expansion/commit/([0-9a-f]{40})\) \| (.*?) \| ([APVX]) \| (.*?) \|", ledger, re.M)
    assert len(rows) == len({r[1] for r in rows}) == 303, "Ledger scope changed"
    actual = set(out("rev-list", UPCOMING, MASTER, "^" + BASE).decode().split())
    assert actual == {r[1] for r in rows}, "Ledger differs from pinned graph"
    patina = tree(PATINA + ":engine")
    target = {"master": tree(MASTER), "upcoming": tree(UPCOMING)}
    entries = []
    prior_by_path = collections.defaultdict(list)
    providers = collections.defaultdict(list)
    # Process topologically: parents precede descendants regardless of ledger order.
    ordered = out("rev-list", "--topo-order", "--reverse", UPCOMING, MASTER,
                  "^" + BASE).decode().split()
    by_sha = {r[1]: r for r in rows}
    with tempfile.TemporaryDirectory() as temp:
        env = dict(os.environ, GIT_INDEX_FILE=str(Path(temp) / "index"))
        git("read-tree", PATINA + ":engine", env=env)
        for sha in ordered:
            number, _, subject, disposition, batch = by_sha[sha]
            parents = out("show", "-s", "--format=%P", sha).decode().split()
            if not parents:
                raise RuntimeError("Unexpected root commit " + sha)
            parent = parents[0]
            paths = changed(parent, sha)
            pre, post = tree(parent), tree(sha)
            evidence = []
            overlaps = set()
            for path in paths:
                state = patina.get(path)
                evidence.append({"path": path, "pre": pre.get(path),
                                 "post": post.get(path), "patina": state,
                                 "pre_match": state == pre.get(path),
                                 "post_match": state == post.get(path),
                                 "target_match": {k: state == t.get(path) for k,t in target.items()},
                                 "post_at_target": {k: post.get(path) == t.get(path) for k,t in target.items()}})
                overlaps.update(prior_by_path[path])
                prior_by_path[path].append(sha)
            patch = out("diff", "--binary", "--full-index", "--no-renames", parent, sha)
            forward = check_patch(patch, env)
            reverse = check_patch(patch, env, True)
            # Lexical leads only: identifiers in added/removed lines are not a dependency proof.
            added, removed = set(), set()
            for line in patch.splitlines():
                if line.startswith((b"+++", b"---")):
                    continue
                if line.startswith((b"+", b"-")):
                    tokens = set(re.findall(rb"\b(?:[A-Z][A-Za-z0-9_]{4,}|[a-z][A-Za-z0-9_]*[A-Z][A-Za-z0-9_]*)\b", line[1:]))
                    (added if line.startswith(b"+") else removed).update(t.decode() for t in tokens)
            candidates = {s: providers[s][:] for s in sorted(added | removed) if providers[s]}
            for symbol in added - removed:
                providers[symbol].append(sha)
            if len(parents) > 1:
                status = "merge-review"
                # Paths changed relative to every parent are resolution candidates, not proof.
                merge_paths = sorted(set.intersection(*(set(changed(p, sha)) for p in parents)))
            else:
                merge_paths = []
                if not paths:
                    status = "empty"
                elif all(e["post_match"] for e in evidence):
                    status = "exact-postimage"
                elif reverse["ok"] and not forward["ok"]:
                    status = "reverse-applicable"
                elif forward["ok"] and not reverse["ok"]:
                    status = "forward-applicable"
                else:
                    status = "review"
            entries.append({"row": int(number), "sha": sha, "subject": subject,
                            "ledger_disposition": disposition, "batch": batch,
                            "parents": parents, "status": status, "files": evidence,
                            "forward": forward, "reverse": reverse,
                            "earlier_path_overlaps": sorted(overlaps),
                            "symbol_overlap_candidates": candidates,
                            "merge_resolution_candidates": merge_paths})
    entries.sort(key=lambda e: e["row"])
    counts = dict(collections.Counter(e["status"] for e in entries))
    (output / "audit.json").write_text(json.dumps({"pins": [BASE, MASTER, UPCOMING, PATINA],
                                               "counts": counts, "entries": entries}, indent=2))
    lines = ["# Upstream audit", "", "Automated evidence only; dependency candidates and applicability are not semantic proof.",
             "", str(counts), "", "| Row | SHA | Batch | Status | Exact paths | Total | Forward | Reverse |",
             "|---:|---|---|---|---:|---:|---|---|"]
    for e in entries:
        lines.append("| {} | {} | {} | {} | {} | {} | {} | {} |".format(
            e["row"], e["sha"][:12], e["batch"], e["status"],
            sum(f["post_match"] for f in e["files"]), len(e["files"]),
            e["forward"]["ok"], e["reverse"]["ok"]))
    (output / "summary.md").write_text("\n".join(lines) + "\n")
    print("\n".join(lines[:6]))
    print("Audited", len(entries), "commits")
if __name__ == "__main__":
    main()
