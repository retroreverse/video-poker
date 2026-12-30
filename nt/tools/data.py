"""Dump a range of a DLL's DATA with the pointers resolved:  python3 -B tools/data.py DLL START STOP"""
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from pe import PE

p = PE(sys.argv[1])
i, stop, rel = int(sys.argv[2], 16) - p.base, int(sys.argv[3], 16) - p.base, p.relocs()
while i < stop:
    if i in rel:
        print(f'{i + p.base:x} -> {p.u32(i):x}')
        i += 4
        continue
    j = i
    while j < stop and j not in rel and j - i < 32: j += 1
    print(f'{i + p.base:x} {p.d[p.off(i):p.off(i) + j - i]!r}')
    i = j
