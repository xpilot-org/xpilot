# XPilot

> Part of [XPilot Web](https://github.com/xpilot-org/xpilot-web), bringing XPilot to the web era. See that repo for the architecture, protocols, and roadmap.

XPilot is a classic multiplayer 2D space game: fly a ship through a shared
world, fight, race, or steal treasures, depending on the map. This repository
is **classic XPilot 4.5.5**, the last classic release, with small fixes so
it builds on a modern Linux toolchain.

It was developed by Bjørn Stabell and Ken Ronny Schouten at the University of
Tromsø, Bert Gijsbers at the University of Amsterdam, and Dick Balaska at
BuckoSoft.COM. Copyright 1991–2002 by the authors; see [License](#license)
and [Authors](#authors). For background and history, see
[XPilot on Wikipedia](https://en.wikipedia.org/wiki/XPilot).

## Play

The easiest way to play is in the browser:

- **Play now:** [https://play.xpilot.org](https://play.xpilot.org)
- **Website:** [https://www.xpilot.org](https://www.xpilot.org)

play.xpilot.org plays in the browser with XPilot JS (a native TypeScript
client) and can also run the original X11 clients (classic, XPilot NG, and
BloodsPilot) in the page. It joins the same servers the native clients use.
See [www.xpilot.org/modern/](https://www.xpilot.org/modern/) for how.

To play natively, build the client below and run `xpilot`. With no extra
arguments it opens the welcome window and lists servers from the meta server.

## The meta server

Public game servers announce themselves to the meta server at
**meta.xpilot.org**. Clients use that directory to find games.

- Game servers report over **UDP port 5500**. A classic `xpilots` server does
  this by default, and refreshes the entry while the game is running.
- People can browse the list on the client's welcome screen, or with
  `telnet meta.xpilot.org 4400` (interactive). Port **4401** is the
  machine-readable list used by clients.
- To join a known server directly: `xpilot -join hostname`
  (default game port **15345**). Use `-port` if the server is on another port.
- To keep a private server off the public list, start it with `+reportMeta`.
- To set the hostname the server advertises, use `-serverHost example.org`.

If the welcome window cannot reach the meta server, join a server by hostname,
or use [play.xpilot.org](https://play.xpilot.org).

## Building

The Unix build uses Imake. The following was verified on a current
Debian/Ubuntu-style Linux with GCC 14:

```sh
sudo apt-get install gcc make xutils-dev \
    libx11-dev libxext-dev libxmu-dev libxt-dev
xmkmf -a
make
```

That produces:

| Binary | Path |
| --- | --- |
| Client | `src/client/xpilot` |
| Server | `src/server/xpilots` |
| Recording player | `src/replay/xp-replay` |
| Map editor | `src/mapedit/xp-mapedit` |

Install with `sudo make install` and `sudo make install.man`. The default
prefix is `/usr/local` (`bin` for the programs, `lib/xpilot` for maps and
other data, man section 6).

Without installing, pass a map path when you start the server, because the
binaries look for data under `/usr/local/lib/xpilot/`.

Edit `Local.config` before `xmkmf -a` if you need a different prefix or
optional features. If you do not have Imake, see `src/Makefile.std` and the
original notes in `INSTALL.txt`.

The client is an X11 program. On macOS that means an X11 server such as
XQuartz, plus Imake and X11 headers; that combination has not been verified
here recently. Historical Visual C++ 6 project files for Windows live under
`src/common/NT/` and `XPilot.dsw`; they are not a modern Windows build path.
Use [play.xpilot.org](https://play.xpilot.org) if you just want to play.

## Running a server and client

From the source tree, after `make`:

```sh
# Terminal 1 — local game on the default Globe map (stays off the public list)
src/server/xpilots +reportMeta -map lib/maps/globe.xp

# Terminal 2 — join it (needs an X display)
src/client/xpilot -join -name Pilot localhost
```

The server listens on UDP port 15345 by default. It starts with up to four
robots unless you pass `-robots 0`. Other shipped maps are in `lib/maps/`
(for example `tournament.xp`, `default.xp`). After `make install` you can
run `xpilots -map globe` and `xpilot` from the regular `PATH`.

See `xpilot(6)` and `xpilots(6)` in `doc/man/` for the full option lists.

## Related projects

These are the public [xpilot-org](https://github.com/xpilot-org) repositories
around this tree, plus the two main later families of the game:

- [xpilot-web](https://github.com/xpilot-org/xpilot-web) — the umbrella for
  bringing XPilot to the web era: protocol specs, the `xpilot-edge`
  WebTransport/WebSocket sidecar for unmodified game servers, and HTTPS meta
  patches (including one for this tree)
- [xpilot-play](https://github.com/xpilot-org/xpilot-play) — the lobby and
  web portal behind [play.xpilot.org](https://play.xpilot.org)
- [xpilot-js](https://github.com/xpilot-org/xpilot-js) — XPilot JS, the
  native TypeScript/Canvas browser client
- [xpilot-meta](https://github.com/xpilot-org/xpilot-meta) — open-source
  HTTPS meta server (`meta2.xpilot.org`)
- [xpilot.org](https://github.com/xpilot-org/xpilot.org) — sources for
  [www.xpilot.org](https://www.xpilot.org)
- [xpilot-ng](https://github.com/ksoderbl/xpilot-ng) — XPilot NG 4.7.3
  (client and server)
- [bloodspilot-clients](https://github.com/ksoderbl/bloodspilot-clients) —
  BloodsPilot X11 clients

Classic, NG, and BloodsPilot clients can join many of the same servers.
[play.xpilot.org](https://play.xpilot.org) shows which client fits a given game.

## Documentation

- `doc/man/` — client, server, replay, and map-editor manual pages
- `doc/CREDITS` — contributor credits
- `doc/FAQ` — the 2002 FAQ (some paths and version numbers are historical)
- `doc/README.MAPS`, `doc/README.MAPS2`, `doc/README.SHIPS` — map and ship
  formats
- `contrib/` — extra tools, including TkXpInterface
- `README.txt` — the original 4.5.5 README
- `INSTALL.txt` — the original Unix install notes

## License

XPilot is free software under the GNU General Public License, version 2 or
later. The `LICENSE` file contains the GPLv2 text. You may not distribute
this project without the documentation, source code, and the `LICENSE` file.

## Authors

XPilot was developed by:

- Bjørn Stabell (University of Tromsø)
- Ken Ronny Schouten (University of Tromsø)
- Bert Gijsbers (University of Amsterdam)
- Dick Balaska (BuckoSoft.COM)

Many other people contributed features, ports, maps, and fixes. The list
is in [`doc/CREDITS`](doc/CREDITS).
