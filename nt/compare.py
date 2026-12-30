"""Compare the built SFAVP.DLL with the original, taken fresh from SFAVPS.Z in the release archive: the whole file, then
the header, every PE section, the relocations and the imports.

    python3 compare.py [-r] [file]      exit 0 only when byte-identical; -r also lists the ranges that differ"""
import struct, subprocess, sys, tempfile
from pathlib import Path
sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
import build


class PE:
    def __init__(self, path):
        self.b = b = path.read_bytes()
        self.pe = pe = struct.unpack_from('<I', b, 60)[0]
        assert b[pe:pe + 4] == b'PE\0\0'
        self.stamp = struct.unpack_from('<I', b, pe + 8)[0]
        count, opt = struct.unpack_from('<H', b, pe + 6)[0], struct.unpack_from('<H', b, pe + 20)[0]
        self.sections = []
        for i in range(count):
            p = pe + 24 + opt + 40 * i
            vsize, rva, size, raw = struct.unpack_from('<4I', b, p + 8)
            self.sections.append((b[p:p + 8].rstrip(b'\0').decode(), vsize, rva, size, raw))

    def data(self, i): return self.b[self.sections[i][4]:self.sections[i][4] + self.sections[i][3]]

    def relocations(self):
        _, _, _, size, p = next(s for s in self.sections if s[0] == '.reloc')
        out, end = set(), p + size
        while p + 8 <= end:
            page, n = struct.unpack_from('<2I', self.b, p)
            if n < 8: break
            out |= {page + (e & 4095) for e, in struct.iter_unpack('<H', self.b[p + 8:p + n]) if e >> 12}
            p += n
        return out

    def time(self):                 # Borland: DOS date in the low word, DOS time in the high word
        d, t = self.stamp & 0xffff, self.stamp >> 16
        return f'{1980 + (d >> 9)}-{d >> 5 & 15:02}-{d & 31:02} {t >> 11:02}:{t >> 5 & 63:02}:{(t & 31) * 2:02}'


def diff(x, y): return sum(p != q for p, q in zip(x, y)) + abs(len(x) - len(y))


def main():
    args = [a for a in sys.argv[1:] if a != '-r']
    built = Path(args[0]) if args else build.OUT / build.DLL
    with tempfile.TemporaryDirectory() as tmp:
        original = build.extract(Path(tmp)) / build.DLL
        same = subprocess.run(['cmp', '-s', str(built), str(original)]).returncode
        A, B, sha = PE(original), PE(built), build.digest(original)
    print(f'original {len(A.b)} bytes  sha256 {sha}\nbuilt    {len(B.b)} bytes  sha256 {build.digest(built)}')
    print(f'TimeDateStamp {A.stamp:08x}/{B.stamp:08x} = {A.time()}/{B.time()}')
    first = min(s[4] for s in A.sections)
    print(f'headers  {diff(A.b[:first], B.b[:first])} of {first} bytes differ')
    print('section  size(o/b)      virtual(o/b)   bytes-diff')
    for i, (a, b) in enumerate(zip(A.sections, B.sections)):
        print(f'{a[0]:8} {a[3]:6}/{b[3]:<6}  {a[1]:6}/{b[1]:<6}  {diff(A.data(i), B.data(i)):8}')
    ra, rb = A.relocations(), B.relocations()
    print(f'sections {len(A.sections)}/{len(B.sections)}, relocations {len(ra)}/{len(rb)}, {len(ra ^ rb)} differ')
    if '-r' in sys.argv:
        bad = [i for i, (x, y) in enumerate(zip(A.b, B.b)) if x != y]
        ranges = []
        for i in bad:
            if ranges and i - ranges[-1][1] < 8: ranges[-1][1] = i
            else: ranges.append([i, i])
        for i, j in ranges[:40]:
            where = next((f'{s[0]} {i - s[4] + s[2]:x}' for s in A.sections if s[4] <= i < s[4] + s[3]), 'header')
            print(f'{where:14} original {A.b[i:min(j + 1, i + 20)].hex(" ")}\n{"":15}built    {B.b[i:min(j + 1, i + 20)].hex(" ")}')
    print(f'cmp -s exit {same}: ' + ('IDENTICAL' if same == 0 else 'DIFFERENT'))
    return same


if __name__ == '__main__':
    sys.exit(main())
