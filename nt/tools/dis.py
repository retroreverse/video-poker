"""Listing of a range of a DLL, with imports and strings named:  python3 -B tools/dis.py DLL START STOP"""
import re, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from pe import PE


def name(pe, stubs, text):
    def one(m):
        v = int(m[1], 16)
        if v in stubs: return stubs[v]
        if v in pe.imp: return '&' + pe.imp[v]
        _, va, vs, _, _ = pe.section('DATA')
        if pe.base + va <= v < pe.base + va + vs:
            s = pe.cstr(v - pe.base)[:40]
            if len(s) > 1 and all(c >= 32 or c in b'\x1b\r\n\t' for c in s): return f'{m[0]} {s.decode("cp437")!r}'
        return m[0]
    return re.sub(r'0x([0-9a-f]{6})\b', one, text)


if __name__ == '__main__':
    pe = PE(sys.argv[1]); stubs = pe.thunks()
    for a, _, t in pe.disasm(int(sys.argv[2], 16), int(sys.argv[3], 16)): print(f'{a:x} {name(pe, stubs, t)}')
