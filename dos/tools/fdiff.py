"""Compare the built SFAVP.DLL with the released one, function by function.

    fdiff.py wg3|wg12              table: for every unit and function, differing instructions
    fdiff.py wg3|wg12 NAME ...     side by side listing of those functions

Functions of the built DLL come from its MAP.  Those of the reference are aligned by matching the
normalised instruction streams of each code segment (addresses and relocated fields blanked)."""
import difflib, re, sys
from pathlib import Path
sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from dis import listing
ROOT = Path(__file__).resolve().parents[1]


def norm(row):
    off, n, text, note = row
    text = re.sub(r'^(j\w+|call|loop\w*|dw) 0x[0-9a-f]+$', r'\1 @', text)
    text = re.sub(r'(ds:|push |,|cs:\[bx[+-])0x([0-9a-f]{3,4})\b(?=\]?$|,)', r'\1#', text)
    text = re.sub(r'(WORD PTR|DWORD PTR|BYTE PTR) (ds|es):0x[0-9a-f]+', r'\1 \2:#', text)
    return text + (' ; ' + re.sub(r'S(\d+):[0-9A-F]+', r'S\1:#', note) if note else '')


def main():
    target = sys.argv[1]; wanted = sys.argv[2:]
    base = ROOT / 'build' / target
    ref, own = ROOT / 'ref' / target / 'SFAVP.DLL', base / 'SFAVP.DLL'
    publics = {}
    for line in (base / 'SFAVP.MAP').read_text('cp437').splitlines():
        m = re.match(r'\s*([0-9A-F]{4}):([0-9A-F]{4})\s+(?:idle\s+|res\s+)?(\S+)\s*$', line)
        if m: publics[int(m[1], 16), int(m[2], 16)] = m[3]
    from ne import NE
    a, b = NE(ref), NE(own)
    total = 0
    for seg in range(1, 1 + sum(s['code'] for s in b.segs)):
        x, y = listing(target, ref, seg), listing(target, own, seg)
        nx, ny = [norm(r) for r in x], [norm(r) for r in y]
        where = 'start'; names = []
        for r in y:
            where = publics.get((seg, r[0]), where); names.append(where)
        names.append(where)
        diffs = {}
        ops = difflib.SequenceMatcher(None, nx, ny, autojunk=False).get_opcodes()
        for tag, i1, i2, j1, j2 in ops:
            if tag != 'equal': diffs.setdefault(names[j1], []).append((i1, i2, j1, j2))
        print(f'segment {seg}: {a.segs[seg-1]["size"]} / {b.segs[seg-1]["size"]} bytes, '
              f'{len(diffs)} functions differ')
        for name, d in diffs.items():
            n = sum(i2 - i1 + j2 - j1 for i1, i2, j1, j2 in d); total += n
            print(f'  {name:18} {n:4} lines in {len(d)} places, ref {x[min(d[0][0], len(x)-1)][0]:04x}')
            if name in wanted:
                for i1, i2, j1, j2 in d:
                    for k in range(max(i1 - 3, 0), i1): print('      ' + nx[k])
                    for k in range(i1, i2): print(f'    - {x[k][0]:04x} {x[k][2]} ; {x[k][3]}')
                    for k in range(j1, j2): print(f'    + {y[k][0]:04x} {y[k][2]} ; {y[k][3]}')
                    print('      --')
    return total != 0


if __name__ == '__main__':
    sys.exit(main())
