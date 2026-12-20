#!/bin/sh
# rom_ok.sh: full build; prints OK when every check passes and the ROM matches.
# A delinks.txt entry whose source file is missing is reported first: the
# build would use the delinked object instead and still pass.
missing=$(cat config/eur/arm9/delinks.txt config/eur/arm9/overlays/*/delinks.txt | grep -E '^\S.*:$' | sed 's/:$//' | while read f; do [ -f "$f" ] || echo "$f"; done)
[ -n "$missing" ] && echo "missing sources: $missing"
rm -f build/eur/arm9.lcf  # not regenerated when symbols.txt changes
python tools/configure.py eur >/dev/null 2>&1
out=$(./ninja.exe -k 0 2>&1)
if echo "$out" | grep -q "dqvi_eur.nds: OK" && ! echo "$out" | grep -q "FAILED"; then echo ROM OK; else echo "$out" | grep -E "FAILED|\.c(pp)?:[0-9]+:" | head -6; fi
