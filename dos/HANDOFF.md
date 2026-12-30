# SFAVP.DLL — Progressive Video Poker 1.03 for DOS (Soft Arts, formerly Logicom)

Both DOS releases of version 1.03 are rebuilt byte for byte from one set of C sources (`SRC/`).

| target | archive | size | SHA-256 | `cmp -s` |
|---|---|---|---|---|
| `wg3` (Worldgroup 3 DOS) | `Progressive Video Poker - SFAVP 1.03 DOS [22e43e].zip` | 50,180 | `2256e822d5cb54a72f6ff760e2c2ede41653536e9282354f8fb135b2eca723e8` | 0 |
| `wg12` (Worldgroup 1/2 DOS) | `Progressive Video Poker - SFAVP 1.03 DOS [6caf5a].zip` | 49,946 | `e04a4882a8ad1b7327140a2ca4ab455e7e80787a47b5523ae5bcb7e4ebb228f5` | 0 |

    python3 build.py [wg3] [wg12]      clean rebuild + cmp (default: both; exit 0 = all identical)
    python3 compare.py [wg3] [wg12]    sizes, hashes, and every segment and relocation
    python3 tools/fdiff.py wg3 [NAME]  differing instructions per function (empty when identical)

`build.py` deletes `build/<target>/work` and the old DLL first and takes the reference DLL out of the vendor's
archive (`SFAVPS.ZIP` inside it) for every build. Output: `build/<target>/SFAVP.DLL` and `.MAP`. The DLL is what
TLINK wrote; nothing is patched afterwards. The builds were only compared, not run on a BBS.

## Toolchain

| | wg3 | wg12 |
|---|---|---|
| compiler | Borland C++ 5.0 (BCC) | Borland C++ 4.52 |
| linker | TLINK 7.1 | TLINK 7.00 (writes linker version 6.1) |
| extender | Phar Lap 286 SDK 3.1: FPDMY, PHAPI | the same, and its C0PHDLL.OBJ |
| host SDK | Worldgroup 3.00 DOS: headers, WGSERVER/GALGSBL .DEF through IMPLIB | Worldgroup 1/2: headers, GALIMP, GSBLIMP |
| start-up | **reconstructed `C0WGDLL.OBJ`** (TASM 4.0) | C0PHDLL.OBJ as shipped |

Compiler options (both, from the SDK): `-2 -P-c -d -mh! -h -Tt -K -c -Ob -Oe -Os -k- -Ol -Op`, warnings.
wg3 adds `-DGCDOS -DGCDOSP -DPACSOFT -DTSC_C`; wg12 `-DTSC_C -DPHARLAP -DWG12` (WG12 is ours).
Linker: `/m /n /s /Twd`, units in the order of `UNITS` in `build.py`, which is the order in the DLL.

**Start-up object.** The start-up object that Galacticomm shipped for BC 5 (`bc5\lib\c0phdll.obj`) has not been
found. The wg3 build uses the reconstruction made for other WG 3.00 DOS modules,
`dedos/research/dos-gsbl-wg3/src96/c0wgdll.asm`. It is assembly, but it stands in for a file of the SDK; it is
not game code, and it fills only code segment 1, 0000-0146, and start-up data. `build.py` checks the hash of its
source, adds an empty FARORDER segment and the public name BCC286_EXE to a staged copy, and checks the hash of the
object. wg12 needs none of this.

**String merging.** The three game units of wg3 (SFAVP, VPPLAY, VPCS) have unmerged duplicate strings, so they are
compiled with `-d-`. The vendor's library units, and everything in wg12, have merged ones (`-d`).

## Sources

`SFAVP.C` (module, menus, Sysop commands), `VPPLAY.C` (bets, cards, hands, jackpot), `VPCS.C` (client/server); the
other units are the vendor's library, also seen in its casino (`SFACAS`). `HOST.H` has all of the host interface;
the sources use the WG3 names and it maps them to the Btrieve routines of WG1/2. Other differences (`#ifdef WG12`):

- `DATETIME.C`: date and time straight from DOS instead of `today()`/`now()`
- `SETOTHER.C`: also sets `othexp`
- `VPCS.C`: the agent's abort routine is the C library's `abort()` in WG1/2 (sic), AGENT.C's empty one in WG3
- `HOST.H`: the host name that is part of the registration text

The names of functions, variables and fields that the DLL does not export are ours. No assembly, `__emit__` or
pragmas and no byte tables in the C code.

One construct is a guess: in `show_player()` the compiler kept the first test of the loop, which it does when the
condition has a second part that is always true. That part is `SHOW_GAMES` here; what the vendor wrote is unknown.

Worth knowing: `maxplr()`, which runs at every bet, appends to a debug file, `SFAVP.DBG`, in both releases.

Registration codes and the values of `.MSG` options are not in the sources or in this file. `SRC/REGCHECK.C` holds
the vendor's check itself, as the DLL does.
