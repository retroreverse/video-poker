"""Clean build of SFAVP.DLL (Progressive Video Poker 1.03, Worldgroup NT, Soft Arts) and comparison with the released one.

    python3 build.py                 delete ref/, obj/, out/ and .wine/, rebuild everything, compare; exit 0 = identical
    python3 build.py quick           the same, but keep the Wine prefix
    python3 build.py try [options]   only compile, into obj/, with extra compiler options

Borland C++ 5.0 (BCC32, TLIB, TLINK32) under Wine, in a private prefix of this folder.  libfaketime holds the clock at
the time of the original link, which TLINK32 writes in the PE header.  TLINK32's output is the DLL; nothing is changed
after the link.
"""
import os, re, shutil, subprocess, sys, tempfile, time, zipfile
from hashlib import sha256
from pathlib import Path
sys.dont_write_bytecode = True

HERE = Path(__file__).resolve().parent
SRC = HERE.parent / 'src'
OBJ, OUT, REF, PREFIX = (HERE / n for n in ('obj', 'out', 'ref', '.wine'))
INC = HERE / 'vendor/inc'
LIB = Path(os.environ.get('WG3_LIB', os.environ.get('WG3_SDK', str(HERE / 'vendor/lib'))))     # Worldgroup headers; import libraries made by Borland's IMPLIB
DEDOS = Path(os.environ.get('RETRO_WORKSPACE', '.'))
BC = DEDOS / 'research/nt-gsbl/toolchain/BC50'
BC5 = DEDOS / 'research/nt-gsbl/toolchain/BC5'         # August 1996: TLIB, and the <sys/...> headers
TLIB = BC5 / 'BIN/TLIB.EXE'
FAKETIME = DEDOS / 'research/elwynor-rebuilds/ezedmpst/classic/EZEDMPST/libfaketime.so.1'
ARCHIVE = Path.home().joinpath('Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/Games/Progressive Video Poker/'
               'Progressive Video Poker - SFAVP 1.03 NT.zip')
DLL = 'SFAVP.DLL'
SHA = 'bc1a70d7d79ed894cff3b194180f36b11a5a094151018eb804fb3802a6052a41'
LINKED = '1999-03-15 02:39:46'                          # PE header; also the time of the DLL in SFAVPS.Z

MODULE = ['SFAVP', 'VPPLAY', 'VPCS']
LIBRARY = ['DATETIME', 'ISACTIVE', 'ROTATE', 'BLANKS', 'ERRMSG', 'SHA', 'ISONLINE', 'PRODUCT', 'NEXTCHAR', 'NEXTWORD',
           'RANDOM', 'REGCHECK', 'SETOTHER', 'SPR2', 'FINDUSER', 'UPTEXT', 'REGLABEL', 'MSGUTIL', 'VSPR2', 'KEYS', 'AGENT',
           'REPLCODE', 'JOINLINE', 'CLIENTXT', 'TRIMLINE']  # the vendor's library, in the order of the DLL
FLAGS = '-w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT'.split()
LINK_FLAGS = '-V3.10 -Tpd -ap -m'
TOOLS = {                                               # Borland C++ 5.0, files of February 1996
    BC / 'BIN/bcc32.exe': '30740914bef52524',
    BC / 'BIN/tlink32.exe': '811f05efdf6e7c3b',
    TLIB: '907b6acb36700199',
    BC / 'LIB/c0d32.obj': 'b9055fd26dfc1359',
    BC / 'LIB/cw32mti.lib': 'f34b5be14c04cc86',
    BC / 'LIB/import32.lib': 'fbea7a2ac0f8ed15',
    LIB / 'wgserver.lib': '8b69ca2630fc1287',
    LIB / 'galgsbl.lib': 'f66af0311b9b16c1',            # it calls the DLL GALGSBL.dll, in capitals
}


def digest(path): return sha256(path.read_bytes()).hexdigest()


def win(path): return 'Z:' + str(path).replace('/', '\\')


def environment(fake=True):
    env = dict(os.environ, DISPLAY='', WAYLAND_DISPLAY='', WINEDEBUG='-all', WINEPREFIX=str(PREFIX), TZ='UTC',
               WINEDLLOVERRIDES='winemenubuilder.exe=d')
    if fake: env.update(LD_PRELOAD=str(FAKETIME), FAKETIME=LINKED, FAKETIME_DONT_FAKE_MONOTONIC='1')
    return env


def run(command, log, env):
    with log.open('wb') as out:                         # a file: Wine's services would keep a pipe open
        rc = subprocess.run([str(c) for c in command], cwd=HERE, env=env, stdin=subprocess.DEVNULL, stdout=out,
                            stderr=subprocess.STDOUT, timeout=300).returncode
    text = log.read_bytes().decode('latin1')
    if rc or re.search(r'^\s*(Error|Fatal)', text, re.M): raise SystemExit(f'{log.name}: exit {rc}\n{text[-3000:]}')
    return [l.strip() for l in text.splitlines() if l.startswith('Warning')]


def stop_wine():
    """End the wineserver of this folder's prefix, and no other."""
    env = environment(False)
    assert env['WINEPREFIX'] == str(PREFIX)
    if PREFIX.exists():
        subprocess.run(['wineserver', '-k'], env=env, stderr=subprocess.DEVNULL)
        subprocess.run(['wineserver', '-w'], env=env, stderr=subprocess.DEVNULL, timeout=60)


def start_wine():
    subprocess.Popen(['wineserver', '-p'], env=environment(), stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL,
                     stderr=subprocess.DEVNULL, start_new_session=True)
    time.sleep(1)


def extract(folder):
    """Unpack SFAVPS.Z of the release archive; return the folder with its files."""
    with zipfile.ZipFile(ARCHIVE) as z: (folder / 'SFAVPS.Z').write_bytes(z.read('SFAVPS.Z'))
    subprocess.run([sys.executable, '-I', str(HERE / 'tools/iszextract.py'), str(folder / 'SFAVPS.Z'),
                    str(folder / 'x')], check=True, stdout=subprocess.DEVNULL)
    assert digest(folder / 'x' / DLL) == SHA, 'not the released DLL'
    return folder / 'x'


def message_header(msg):
    """The option and message numbers: the position in the .MSG file, not counting LANGUAGE."""
    text, names, pos = msg.read_bytes().decode('latin1'), [], 0
    while (start := text.find('{', pos)) >= 0:
        end = text.index('}', start)
        while text[end - 1] == '~': end = text.index('}', end + 1)          # ~} is a brace in the text
        name = re.search(r'(?m)^([A-Z][A-Z0-9]*)[ \t]*$', text[pos:start])
        if name and name[1] != 'LANGUAGE': names.append(name[1])
        pos = end + 1
    return ''.join(f'#define {n:<8} {i}\r\n' for i, n in enumerate(names))


def check_inputs():
    for path, sha in TOOLS.items(): assert digest(path).startswith(sha), f'{path} is not the expected file'
    for line in (HERE / 'vendor/SHA256SUMS').read_text().splitlines():
        sha, name = line.split()
        assert digest(INC / name) == sha, name
    for path in sorted(SRC.glob('*.[CH]')):             # no assembler, no raw bytes
        text = path.read_text('utf-8')
        for what, rule in (('assembler', r'\b(_{0,2}asm|__emit__)\b|#pragma'), ('raw bytes', r'\\x[0-9a-fA-F]'),
                           ('raw bytes', r'(\b0[xX][0-9a-fA-F]{1,2}\s*,\s*){2}0[xX]')):
            assert not re.search(rule, text), f'{path.name}: {what}'


def main():
    mode, extra = (sys.argv[1] if len(sys.argv) > 1 else ''), sys.argv[2:]
    check_inputs()
    stop_wine()
    for d in [REF, OBJ, OUT] + ([] if mode else [PREFIX]): shutil.rmtree(d, ignore_errors=True)
    for d in (REF, OBJ, OUT): d.mkdir()
    with tempfile.TemporaryDirectory() as tmp:
        files = extract(Path(tmp))
        for name in (DLL, 'SFAVP.MSG'): shutil.copyfile(files / name, REF / name)
    (OBJ / 'SFAVPM.H').write_bytes(message_header(REF / 'SFAVP.MSG').encode('ascii'))
    for path in sorted(SRC.glob('*.[CH]')):             # the sources are UTF-8, the compiler wants code page 437
        (OBJ / path.name).write_bytes('\r\n'.join(path.read_text('utf-8').splitlines() + ['']).encode('cp437'))
    if not (PREFIX / 'system.reg').exists():
        PREFIX.mkdir(exist_ok=True)
        run(['wineboot', '-u'], OUT / 'WINEBOOT.LOG', environment(False))
        stop_wine()
    start_wine()
    try:
        for unit in MODULE + LIBRARY:
            merge = [] if unit in MODULE else ['-d']    # only the library has equal strings merged
            warnings = run(['wine', BC / 'BIN/bcc32.exe', *FLAGS, *merge, *extra, *('-I' + win(d) for d in
                            (OBJ, INC, BC / 'INCLUDE', BC5 / 'INCLUDE')), '-o' + win(OBJ / f'{unit}.OBJ'), win(OBJ / f'{unit}.C')],
                           OBJ / f'{unit}.LOG', environment())
            if warnings: print(f'{unit}: {len(warnings)} warnings', *warnings, sep='\n    ')
        print(f'BCC32: {len(MODULE + LIBRARY)} units compiled')
        if mode == 'try': return 0
        # Relative names: TLIB takes the hyphens in this folder's name for operations.
        (OBJ / 'SFALIB.RSP').write_text(' &\n'.join(f'+obj\\{u}.OBJ' for u in LIBRARY) + '\n')
        run(['wine', TLIB, r'obj\SFALIB.LIB', '/C', r'@obj\SFALIB.RSP'], OBJ / 'TLIB.LOG', environment())
        objects = [BC / 'LIB/c0d32.obj', *(OBJ / f'{u}.OBJ' for u in MODULE)]
        # The vendor's library comes after Borland's: its routines follow the C runtime's in the DLL.
        libraries = [BC / 'LIB/cw32mti.lib', OBJ / 'SFALIB.LIB', BC / 'LIB/import32.lib', LIB / 'wgserver.lib',
                     LIB / 'galgsbl.lib']
        (OUT / 'LINK.RSP').write_text(f'{LINK_FLAGS} {" ".join(map(win, objects))},{win(OUT / DLL)},'
                                      f'{win(OUT / "SFAVP.MAP")},+\n' + ' +\n'.join(map(win, libraries)) +
                                      f',{win(SRC / "SFAVP.DEF")}\n')
        run(['wine', BC / 'BIN/tlink32.exe', '@' + win(OUT / 'LINK.RSP')], OUT / 'LINK.LOG', environment())
        print('TLINK32: exit 0')
    finally:
        stop_wine()
    return subprocess.run([sys.executable, '-B', str(HERE / 'compare.py')]).returncode


if __name__ == '__main__':
    sys.exit(main())
