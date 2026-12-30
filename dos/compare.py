"""Compare the built SFAVP.DLL files with the released ones, segment by segment.

    python3 compare.py [wg3] [wg12]       (default: both)

Prints size, SHA-256 and cmp status, then for every segment the sizes, differing bytes and differing
relocations, and at the end the parts of the file outside the segments.  Exit 0 only if all are identical."""
import subprocess, sys
from collections import Counter
from hashlib import sha256
from pathlib import Path
sys.dont_write_bytecode = True
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE / 'tools'))
from ne import NE


def compare(name):
    ref, own = HERE / 'ref' / name / 'SFAVP.DLL', HERE / 'build' / name / 'SFAVP.DLL'
    a, b = NE(ref), NE(own)
    print(f'{name}: {own.relative_to(HERE)}')
    for label, x in ('reference', a), ('built', b):
        print(f'  {label:9} {len(x.b)} bytes  sha256 {sha256(x.b).hexdigest()}  '
              f'linker {x.b[x.h + 2]}.{x.b[x.h + 3]}  modules {",".join(x.mods)}')
    print(f'  segments {len(a.segs)}/{len(b.segs)}   exports {"same" if a.entries == b.entries else "DIFFER"}'
          f'   names {"same" if a.names == b.names else "DIFFER"}')
    print('  seg kind   ref size  own size  bytes differ  relocs ref/own  relocs differ')
    rels = lambda x, n: Counter((r['off'], r['type'], r['add'], r['target']) for r in x.rels if r['seg'] == n)
    totals = [0, 0, 0]
    for s, t in zip(a.segs, b.segs):
        ra, rb = rels(a, s['n']), rels(b, s['n'])
        n = sum(x != y for x, y in zip(s['data'], t['data'])) + abs(s['size'] - t['size'])
        d = sum(((ra - rb) + (rb - ra)).values())
        head = (s['flags'], s['alloc']) != (t['flags'], t['alloc'])
        totals = [totals[0] + n, totals[1] + sum(ra.values()), totals[2] + d]
        print(f'  {s["n"]:3} {"code" if s["code"] else "data"} {s["size"]:9} {t["size"]:9} {n:13}'
              f' {sum(ra.values()):8}/{sum(rb.values()):<6} {d:13}' + ('  FLAGS/ALLOC DIFFER' if head else ''))
    print(f'  total: {totals[0]} segment bytes differ; {totals[2]} of {totals[1]} fixup places differ')
    first = min(s['start'] for s in a.segs if s['size'])
    print(f'  headers and tables (before {first:#x}): {"same" if a.b[:first] == b.b[:first] else "DIFFER"}')
    status = subprocess.run(['cmp', '-s', own, ref]).returncode
    print(f'  cmp -s exit {status}')
    return status


if __name__ == '__main__':
    sys.exit(max([compare(n) for n in (sys.argv[1:] or ('wg3', 'wg12'))]))
