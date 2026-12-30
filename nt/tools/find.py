"""Find the functions of one DLL (by its .MAP) in another, addresses masked:  python3 -B tools/find.py DLL MAP OTHER [LOW]"""
import re, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from pe import PE


def publics(path):
    out = {}
    for line in Path(path).read_text('latin1').splitlines():
        m = re.match(r'\s*(\d{4}):([0-9A-Fa-f]{8})\s+(?:Idle\s+)?(\S.*)$', line)
        if m and ':' not in m[3]: out[(int(m[1]), int(m[2], 16))] = m[3].strip()
    return out


def code(pe):
    _, va, vs, rp, rs = pe.section('CODE')
    return va, pe.d[rp:rp + rs]


if __name__ == '__main__':
    a, b = PE(sys.argv[1]), PE(sys.argv[3])
    low = int(sys.argv[4], 16) if len(sys.argv) > 4 else 0
    va, ca = code(a); vb, cb = code(b); rel = a.relocs(); pub = publics(sys.argv[2])
    starts = sorted(o for s, o in pub if s == 1) + [len(ca)]
    for o, e in zip(starts, starts[1:]):
        if o < low: continue
        body = ca[o:e]; mask = set()
        for i in range(len(body)):
            if va + o + i in rel: mask.update(range(i, i + 4))
        for i, c in enumerate(body[:-4]):
            if c in (0xe8, 0xe9) and i not in mask:
                t = int.from_bytes(body[i + 1:i + 5], 'little', signed=True) + o + i + 5
                if 0 <= t < len(ca): mask.update(range(i + 1, i + 5))
        rx = b''.join(b'.' if i in mask else re.escape(body[i:i + 1]) for i in range(len(body)))
        hits = [f'{b.base + vb + m.start():x}' for m in re.finditer(rx, cb, re.S)]
        print(f'{a.base + va + o:x} {e - o:5} {pub[1, o]:30} {" ".join(hits[:4]) or "-"}')
