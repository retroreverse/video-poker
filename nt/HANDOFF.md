# games/video-poker-nt: HANDOFF (2026-12-23)

Progressive Video Poker, SFAVP 1.03 for Worldgroup NT (`SFAVP.DLL`, Soft Arts).

**Status: byte-identical.** `out/SFAVP.DLL` is TLINK32's own output, 32,768 bytes, `cmp -s` exit 0.
SHA-256, built and released: `bc1a70d7d79ed894cff3b194180f36b11a5a094151018eb804fb3802a6052a41`.

    python3 build.py             # deletes ref/, obj/, out/ and .wine/, rebuilds everything, compares; exit 0 = identical
    python3 compare.py -r        # whole file against a fresh extraction, then section by section
    python3 -B tools/fdiff.py    # function by function, addresses masked

The reference is in `SFAVPS.Z` (InstallShield 3) of `Progressive Video Poker - SFAVP 1.03 NT.zip`;
`tools/iszextract.py` unpacks it.

## Files

- `src/SFAVP.C`, `VPPLAY.C`, `VPCS.C`: the module. The other 25 units are the vendor's library.
- `SFAVPM.H` (message numbers) is generated in `obj/` from the archive's `SFAVP.MSG`.
- `vendor/`: Worldgroup headers and import libraries, the same as in `../sea-battle-nt`.
- **Do not publish** `REGCHECK.C` (it has the vendor's hash constant), `ref/`, `obj/` or `out/`.

## Toolchain

Borland C++ 5.0, files of February 1996, under Wine, as for Sea Battle NT. `build.py` checks the hashes.

- `BCC32 -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT`, and `-d` for the library only: equal strings are not merged in
  the module's three units.
- **`-a8`, not the `-a4` of Sea Battle**: the packets of `VPCS.C` have doubles on 8-byte boundaries.
- `TLIB /C` makes `SFALIB.LIB`.
- `TLINK32 1.6.71 -V3.10 -Tpd -ap -m`: `C0D32 SFAVP VPPLAY VPCS`, then `CW32MTI SFALIB IMPORT32 wgserver galgsbl`, with
  `SFAVP.DEF`, whose export order is that of the DOS version.
- libfaketime holds 1999-03-15 02:39:46 (UTC), also the time of the DLL in `SFAVPS.Z`. TimeDateStamp `14f7266f` is
  Borland's: DOS date in the low word, DOS time in the high word. Tools that read it as Unix time show 1981.
- Wine: prefix `.wine/` here, `winemenubuilder.exe=d`; `wineserver -k` runs only with that prefix.

## Differences from the DOS source (`../video-poker-dos/SRC`)

The game, its texts and its commands are the same. What differs:

- Host name in the registration text: `WG3NT` (DOS: `WG3D`, `WG12`).
- Records keep 16-bit fields (`short`) but are aligned: player and control are 496 bytes (DOS 506), a session 652.
- The packets for the client program are aligned: `percent` moves from +24 to +28 in `sau:stats`, a game of `sau:user`
  takes 40 bytes instead of 36. The fixed part of a reply is counted as the size of the structure less one, so the
  replies with a text at the end carry some more bytes than the text needs.
- New: field descriptions (`statfda`, `gamefda`, `userfda`) for `sau:stats` and `sau:user`, sent through a new library
  global, `rspfda`; `cs_session()` clears it. `gamefda` counts from the start of a game.
- `DATETIME.C`, `BLANKS.C`, `ROTATE.C`, `SHA.C`, `VSPR2.C`, `JOINLINE.C`, `TRIMLINE.C`, `rank_hand()` and the lengths in
  `AGENT.C` use `short` where a DOS `int` was 16 bits.
- The agent table's last pointer goes to the C library's `abort()`, as in the WG1/2 DOS version, not to the empty one in
  `AGENT.C`: Borland's library is searched first. If the server ever calls it, it ends the process.
- `show_player()` needs no `SHOW_GAMES`, the guess that the DOS source has in its loop.
- Same logic, other form, because BCC32 compiles the forms differently: `jackpot()`, the jackpot increase in `play()`,
  the last switch of `vp_command()`, `is_active()`, `next_word()`.

As in DOS, `maxplr()` appends to a debug file, `SFAVP.DBG`, at every bet.

## Limits

- The match proves code and data, not names, comments or layout. Names are ours, except the exported ones and `abort`.
- The DLL was not run on a BBS.
- `src/` has no assembler and no `#pragma`. The only row of hex numbers is the published SHA-1 start values.
- Nothing outside this directory was changed; nothing was committed.
