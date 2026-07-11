<div align="center">

  <a href="https://attaky.com">
    <img alt="Attaky" src="./assets/attaky-logo-horizontal.png" width="32%" />
  </a>

  <h2>Retro-Go — Attaky Retro Series overlay</h2>

  <p>
    <img src="https://img.shields.io/badge/series-Attaky_Retro_Series-C0252B?style=flat-square" alt="Attaky Retro Series" />
    <a href="./COPYING"><img src="https://img.shields.io/badge/license-GPL_2.0-blue?style=flat-square" alt="License" /></a>
    <a href="https://discord.attaky.com"><img src="https://img.shields.io/badge/Discord-attaky-5865F2?style=flat-square&logo=discord&logoColor=white" alt="Discord" /></a>
  </p>

  <a href="https://attaky.com">Attaky home</a>
  &nbsp;·&nbsp;
  <a href="https://discord.attaky.com">Discord</a>

</div>

> This is an **overlay** for [Retro-Go](https://github.com/ducalex/retro-go) — it adds a
> new build target (`ATK-RetroSeries-V1`) for the **Attaky Retro series** handheld, plus a
> small set of framework patches, on top of upstream Retro-Go **1.44**.
>
> **This repository does not redistribute Retro-Go or its bundled emulator cores.** Upstream
> Retro-Go is pulled directly from `ducalex/retro-go` as a pinned **git submodule**; only
> Attaky's own additions live here. This keeps each upstream component under its own author's
> license and terms — you obtain them from upstream, not from us.
>
> **Modified by Attaky in 2025-2026** (GPL-2.0 §2(a) notice): this overlay adds the
> `ATK-RetroSeries-V1` target (adapted from Retro-Go's target templates, with Attaky's
> hardware configuration), its gamepad input mapping, a battery readout path, and registers
> the target in the build. All of it is a derivative work of Retro-Go and is licensed under
> **GPL-2.0** (see [`COPYING`](./COPYING)), matching upstream; Attaky's own contributions are
> © 2025-2026 Attaky.

## What this overlay adds

- **`ATK-RetroSeries-V1` build target** — target definition, display/input/SD config, and board docs for the Attaky Core + Gamepad hardware (`overlay/`, adapted from Retro-Go's target templates with Attaky's hardware configuration).
- **Gamepad input mapping** — D-pad and action buttons wired to the launcher and every emulator (patch to `rg_input.c`).
- **Battery voltage readout fix** — corrects the on-screen battery voltage on Attaky hardware (patch to `rg_input.c`).
- **Build integration** — registers the target (`config.h`) and makes it the default build target (`rg_tool.py`); adds the board to the supported-devices list.

Everything else — the launcher, the emulators, save states, cover art — is upstream Retro-Go, unchanged, fetched from `ducalex/retro-go`.

## Build

Requires an activated **ESP-IDF** toolchain (see the upstream [Retro-Go development docs](https://github.com/ducalex/retro-go#development)).

```sh
# 1. Clone this overlay (submodule pulls upstream Retro-Go 1.44)
git clone --recurse-submodules https://github.com/Attaky-Module/retro-go.git
cd retro-go

# 2. Build the Attaky target (fetches upstream, applies the overlay + patches, builds)
./build.sh          # build
./build.sh run      # build, flash, and open a serial monitor on a connected board
```

`build.sh` forwards its argument to Retro-Go's `rg_tool.py`, so any rg_tool command works
(`build`, `run`, `flash`, `monitor`, …). Note `flash` alone does not build first — use
`build` (or `run`) to produce a fresh binary.

`build.sh` is a thin wrapper. If you prefer to do it by hand:

```sh
git submodule update --init upstream          # upstream Retro-Go 1.44
cp -R overlay/. upstream/                      # ATK-RetroSeries-V1 target + assets
for p in patches/*.patch; do git -C upstream apply "$PWD/$p"; done
cd upstream && ./rg_tool.py --target ATK-RetroSeries-V1 build
```

## What's in here

| Path | Contents |
|------|----------|
| `upstream/` | Git submodule → `ducalex/retro-go` pinned to release **1.44** (not hosted here) |
| `overlay/` | The `ATK-RetroSeries-V1` target at its real tree paths — adapted from Retro-Go's target templates, with Attaky's hardware config |
| `patches/` | Small patches to four upstream framework files (target registration, input map, default target, device list) |
| `build.sh` | Fetches upstream, applies the overlay, builds |
| `VERSION` | `1.44-A001` (upstream 1.44 + Attaky revision A001) |

## License

The contents of this overlay are licensed under **GPL-2.0** ([`COPYING`](./COPYING)), the same
license as upstream Retro-Go. Upstream Retro-Go and its bundled third-party emulator cores
remain under their respective authors' licenses and are obtained directly from
[`ducalex/retro-go`](https://github.com/ducalex/retro-go); this repository does not redistribute them.

## Support

- **Attaky Retro series / this overlay** — Attaky [Discord](https://discord.attaky.com)
- **Retro-Go itself / the emulators** — file upstream at [`ducalex/retro-go`](https://github.com/ducalex/retro-go/issues)
