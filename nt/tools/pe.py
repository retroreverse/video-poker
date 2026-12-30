"""Small PE reader: sections, relocations, imports, and objdump listings with the addresses masked or named."""
import re, struct, subprocess


class PE:
    def __init__(self, path):
        self.path, self.d = str(path), open(path, 'rb').read()
        d = self.d
        pe = struct.unpack_from('<I', d, 60)[0]
        n = struct.unpack_from('<H', d, pe + 6)[0]
        self.stamp = struct.unpack_from('<I', d, pe + 8)[0]
        self.base = struct.unpack_from('<I', d, pe + 52)[0]
        first = pe + 24 + struct.unpack_from('<H', d, pe + 20)[0]
        self.headers = struct.unpack_from('<I', d, pe + 84)[0]
        self.sections = []
        for i in range(n):
            name, vs, va, rs, rp = struct.unpack_from('<8sIIII', d, first + 40 * i)
            self.sections.append((name.rstrip(b'\0').decode(), va, vs, rp, rs))
        self.imp = self._imports()

    def off(self, rva):
        for _, va, vs, rp, rs in self.sections:
            if va <= rva < va + max(vs, rs): return rp + rva - va
        return None

    def section(self, name): return next(s for s in self.sections if s[0] == name)

    def u32(self, rva): return struct.unpack_from('<I', self.d, self.off(rva))[0]

    def cstr(self, rva):
        o = self.off(rva)
        return self.d[o:self.d.index(b'\0', o)]

    def relocs(self):
        _, va, vs, rp, rs = self.section('.reloc')
        out, p = set(), rp
        while p < rp + rs:
            page, size = struct.unpack_from('<II', self.d, p)
            if not size: break
            for i in range(p + 8, p + size, 2):
                e = struct.unpack_from('<H', self.d, i)[0]
                if e >> 12: out.add(page + (e & 4095))
            p += size
        return out

    def _imports(self):
        out, p = {}, self.section('.idata')[1]
        while True:
            names, _, _, dll, iat = struct.unpack_from('<5I', self.d, self.off(p))
            if not iat: return out
            i = 0
            while (r := self.u32((names or iat) + 4 * i)):
                out[self.base + iat + 4 * i] = self.cstr(r + 2).decode()
                i += 1
            p += 20

    def disasm(self, start, stop):
        """[(address, bytes, text)]; jumps through the import table are named."""
        text = subprocess.run(['objdump', '-d', '-w', '-z', '-M', 'intel', f'--start-address={start:#x}',
                               f'--stop-address={stop:#x}', self.path], capture_output=True, text=True).stdout
        rows = []
        for line in text.splitlines():
            m = re.match(r'\s*([0-9a-f]+):\t([0-9a-f ]+?)\s*\t(.*)', line)
            if m: rows.append((int(m[1], 16), bytes.fromhex(m[2]), re.sub(r'\s+', ' ', m[3].strip())))
        return rows

    def thunks(self):
        """jmp [import] stubs at the end of CODE: address -> name"""
        _, va, vs, rp, rs = self.section('CODE')
        out = {}
        for m in re.finditer(rb'\xff\x25(....)', self.d[rp:rp + rs], re.S):
            t = struct.unpack('<I', m[1])[0]
            if t in self.imp: out[self.base + va + m.start()] = self.imp[t]
        return out
