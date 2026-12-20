#!/usr/bin/env python3
"""Renames placeholder names (unkfunc_XXXXXXXX, func_XXXXXXXX, data_XXXXXXXX...)
everywhere: sources, headers and the symbols.txt files (plain and mangled
names). The ROM does not change: check with `sh tools/rom_ok.sh`.

usage: rename.py RENAMES [--also DIR ...] [--dry]
  RENAMES: a text file of 'old new' lines (# comments allowed)
  --also: other trees to rename in too (e.g. the PC port's game/ and native/)

Only names that identify one thing are accepted as 'old': names holding an
address, or Unk* names (classes, structs, functions). 'new' must not exist yet
as a word in the sources (a member: in its class). A file named after an old
name (UnkFoo.cpp, UnkFoo.hpp) is renamed too, with its includes and unit path.
"""
import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SOURCE_DIRS = ["src", "include", "libs"]
SUFFIXES = {".c", ".cpp", ".h", ".hpp", ".inc"}
PLACEHOLDER = re.compile(r"^(?:(?:unkfunc|func|data|unk|FUN|func_ov\d+|data_ov\d+)_(?:ov\d+_)?[0-9a-f]{8}|Unk[A-Z0-9]\w*)$")
# also renamed in: unit paths (delinks.txt) and the build script's overrides
CONFIG_TEXTS = ["config/**/delinks.txt", "tools/configure.py"]


def read(path):
    with open(path, encoding="utf-8", errors="surrogateescape", newline="") as f:
        return f.read()


def write(path, text):
    with open(path, "w", encoding="utf-8", errors="surrogateescape", newline="") as f:
        f.write(text)


def source_files(base):
    for top in SOURCE_DIRS + ["native", "game"]:
        d = base / top
        if d.is_dir():
            for p in d.rglob("*"):
                if p.suffix in SUFFIXES and p.is_file():
                    yield p


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("renames")
    parser.add_argument("--also", action="append", default=[])
    parser.add_argument("--dry", action="store_true")
    parser.add_argument("--any", action="store_true", help="accept any identifier as old (it must be defined in one place)")
    args = parser.parse_args()

    pairs = []
    for line in read(args.renames).splitlines():
        line = line.split("#", 1)[0].strip()
        if not line:
            continue
        old, new = line.split()[:2]
        if not args.any and not PLACEHOLDER.match(old):
            sys.exit(f"not a placeholder name: {old}")
        if not re.match(r"^[A-Za-z_]\w*$", new):
            sys.exit(f"not an identifier: {new}")
        pairs.append((old, new))

    trees = [ROOT] + [Path(a).resolve() for a in args.also]
    files = {t: list(source_files(t)) for t in trees}
    texts = {p: read(p) for t in trees for p in files[t]}

    # new names must be new: free names anywhere, members in their classes
    for old, new in pairs:
        classes = set()
        if not re.match(r"^Unk[A-Z0-9]", old):  # a type name is checked as a free name
            for p in files[ROOT]:
                if old in texts[p]:
                    classes.update(re.findall(r"(\w+)::%s\b" % re.escape(old), texts[p]))
        if len(classes) > 1:
            sys.exit(f"{old} names members of several classes: {sorted(classes)}")
        if classes:
            for p in files[ROOT]:
                text = texts[p]
                if not any(cls in text for cls in classes):
                    continue
                for cls in classes:
                    if re.search(r"\b%s::%s\b" % (re.escape(cls), re.escape(new)), text):
                        sys.exit(f"{cls}::{new} already exists: {p}")
                    body = re.search(r"\b(?:struct|class)\s+%s\b[^;{]*\{(.*?)\n\};" % re.escape(cls), text, re.S)
                    if body and re.search(r"\b%s\s*\(" % re.escape(new), body.group(1)):
                        sys.exit(f"{cls} already declares {new}: {p}")
        else:
            word = re.compile(r"\b%s\b" % re.escape(new))
            clash = [p for p in files[ROOT] if new in texts[p] and word.search(texts[p])]
            if clash:
                sys.exit(f"{new} already used: {clash[0]}")

    for pattern in CONFIG_TEXTS:
        for p in ROOT.glob(pattern):
            texts[p] = read(p)

    changed = set()
    for old, new in pairs:
        word = re.compile(r"\b%s\b" % re.escape(old))
        for p, text in texts.items():
            if old in text:
                new_text = word.sub(new, text)
                if new_text != text:
                    texts[p] = new_text
                    changed.add(p)

    # symbols.txt: plain names, and mangled ones (<length><name>)
    symbol_files = list((ROOT / "config").rglob("symbols.txt"))
    symbol_changes = 0
    for p in symbol_files:
        text = read(p)
        new_text = text
        for old, new in pairs:
            new_text = re.sub(r"(?m)^%s(?= )" % re.escape(old), new, new_text)
            new_text = re.sub(r"(?<![0-9])%d%s" % (len(old), re.escape(old)), "%d%s" % (len(new), new), new_text)
            # names made from a unit's file name (__sinit_UnkFoo.cpp, .p__sinit_UnkFoo.cpp)
            new_text = re.sub(r"(?<=_)%s(?=\.c(?:pp)?\b)" % re.escape(old), new, new_text)
        if new_text != text:
            symbol_changes += sum(1 for a, b in zip(text.splitlines(), new_text.splitlines()) if a != b)
            if not args.dry:
                write(p, new_text)

    moves = []
    for t in trees:
        for p in files[t]:
            for old, new in pairs:
                if p.stem == old:
                    target = p.with_name(new + p.suffix)
                    if target.exists():
                        sys.exit(f"{target} already exists")
                    moves.append((p, target))

    if not args.dry:
        for p in changed:
            write(p, texts[p])
        for a, b in moves:
            a.rename(b)
    print(f"{len(pairs)} names; {len(changed)} files, {symbol_changes} symbol lines, {len(moves)} files renamed" + (" (dry run)" if args.dry else ""))


if __name__ == "__main__":
    main()
