"""Compare the code of the built DLL with the original, function by function, addresses masked.

    python3 -B tools/fdiff.py              the functions that differ
    python3 -B tools/fdiff.py NAME ...     the differing instructions of these
For the functions of REGCHECK.C no constant and no text is shown."""
import difflib, re, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from pe import PE
from find import publics

TARGET = {}                                             # (file, address) -> where a jump or call goes
HIDDEN = {'_regkey', '_regcheck', '_find_key_edition', '_set_edition', '_regguard'}


def listing(pe):
    _, va, vs, _, rs = pe.section('CODE'); _, dva, dvs, _, _ = pe.section('DATA')
    stubs = pe.thunks(); out = []

    def one(m):
        v = int(m[1], 16)
        if v in stubs: return stubs[v]
        if v in pe.imp: return '&' + pe.imp[v]
        if pe.base + dva <= v < pe.base + dva + dvs:
            s = pe.cstr(v - pe.base)[:30]
            return repr(s.decode('cp437')) if len(s) > 1 and all(c >= 32 or c in b'\x1b\r\n\t' for c in s) else 'DATA'
        return 'CODE' if pe.base + va <= v < pe.base + va + rs else m[0]
    for a, _, t in pe.disasm(pe.base + va, pe.base + va + rs):
        m = re.match(r'(j\w+|call) 0x([0-9a-f]+)$', t)
        if m and int(m[2], 16) not in stubs:
            TARGET[pe.path, a] = int(m[2], 16)
            t = m[1] + (' CODE' if m[1] == 'call' else ' L')
        out.append((a, re.sub(r'0x([0-9a-f]{6})\b', one, t)))
    return out


def main():
    ref, new = PE(HERE.parent / 'ref/SFAVP.DLL'), PE(HERE.parent / 'out/SFAVP.DLL')
    a, b = listing(ref), listing(new)
    pub = {new.base + new.section('CODE')[1] + o: n for (s, o), n in publics(HERE.parent / 'out/SFAVP.MAP').items() if s == 1}
    name, names = '?', []
    for x, _ in b:
        name = pub.get(x, name); names.append(name)
    ops = difflib.SequenceMatcher(None, [t for _, t in a], [t for _, t in b], autojunk=False).get_opcodes()
    bad, want = {}, sys.argv[1:]
    same = {a[i + n][0]: b[k + n][0] for op, i, j, k, l in ops if op == 'equal' for n in range(j - i)}
    for x, y in same.items():                           # equal instructions that jump to different places
        p, q = TARGET.get((ref.path, x)), TARGET.get((new.path, y))
        if p != q and same.get(p) != q: print(f'{x:x} goes to {p:x}, the built one at {y:x} to {q:x}')
    for op, i, j, k, l in ops:
        if op == 'equal': continue
        n = names[min(k, len(names) - 1)]
        bad.setdefault(n, []).append((i, j, k, l))
    if not want:
        for n, hunks in bad.items():
            print(f'{n:26} {len(hunks):3} hunks  {sum(j - i for i, j, _, _ in hunks):4} / {sum(l - k for _, _, k, l in hunks):4}  '
                  f'original at {a[min(hunks[0][0], len(a) - 1)][0]:x}')
        print(f'{len(bad)} of {len(pub)} public names; {len(a)} / {len(b)} instructions')
        return
    for n in want:
        print(f'==== {n}')
        hide = (lambda t: re.sub(r'0x[0-9a-f]+|\'.*\'', '#', t)) if n in HIDDEN else str
        for i, j, k, l in bad.get(n, []):
            print(f'--- {a[max(i - 1, 0)][0]:x} {hide(a[max(i - 1, 0)][1])}')
            for x, t in a[i:j]: print(f'  o {x:x} {hide(t)}')
            for x, t in b[k:l]: print(f'  b {x:x} {hide(t)}')


main()
