# Die Hard Trilogy decompilation *in progress*

A byte-matching decompilation of Die Hard Trilogy (PlayStation, 1996). See `docs/code-map.md` for where the code lives on the disc and `docs/compiler-notes.md` for the toolchain.

This repository contains no game data. You need your own copy of the game.

## Progress

<p align="center">
  <a href="https://bytematch.dev/FeverDreams420/die-hard-trilogy-decomp"><img alt="Code matched" src="https://bytematch.dev/FeverDreams420/die-hard-trilogy-decomp.svg?label=Code%20matched&measure=matched_code_percent&style=for-the-badge"></a>
  <a href="https://bytematch.dev/FeverDreams420/die-hard-trilogy-decomp"><img alt="Functions" src="https://bytematch.dev/FeverDreams420/die-hard-trilogy-decomp.svg?label=Functions&measure=matched_functions&style=for-the-badge"></a>
</p>
<p align="center">
  <a href="https://bytematch.dev/FeverDreams420/die-hard-trilogy-decomp"><img alt="Die Hard" src="https://bytematch.dev/FeverDreams420/die-hard-trilogy-decomp.svg?label=Die%20Hard&measure=matched_code_percent&category=dh1&style=for-the-badge"></a>
  <a href="https://bytematch.dev/FeverDreams420/die-hard-trilogy-decomp"><img alt="Die Harder" src="https://bytematch.dev/FeverDreams420/die-hard-trilogy-decomp.svg?label=Die%20Harder&measure=matched_code_percent&category=dh2&style=for-the-badge"></a>
  <a href="https://bytematch.dev/FeverDreams420/die-hard-trilogy-decomp"><img alt="With a Vengeance" src="https://bytematch.dev/FeverDreams420/die-hard-trilogy-decomp.svg?label=With%20a%20Vengeance&measure=matched_code_percent&category=dh3&style=for-the-badge"></a>
</p>

The badges count bytes of each game's code that build from matching C, and link to the full breakdown on [bytematch.dev](https://bytematch.dev/FeverDreams420/die-hard-trilogy-decomp). `python3 tools/progress.py` prints the same figures from a local build.

`make report` writes them to `build/report.json` in objdiff's report format, with one unit per C file and one category per game. `make upload-progress` checks the build, then sends that report for the current commit, which updates the badges. It needs the project's upload token, either in `BYTEMATCH_TOKEN` or in `~/.bytematch_token`, and no uncommitted changes. Keep the token out of the repo.

If you want to help, read [CONTRIBUTING.md](CONTRIBUTING.md) first. The [code map](docs/code-map.md) shows where everything lives on the disc.


## Build environment

The project builds under **Linux or WSL2**. It is developed on Ubuntu 24.04 in WSL2. You can keep the repo on the Windows side (for example `C:\src\die-hard-trilogy-decomp`, which WSL sees as `/mnt/c/src/die-hard-trilogy-decomp`), so Windows tools such as Ghidra and DuckStation share one copy with the build.

Ubuntu packages:

```
sudo apt install binutils-mipsel-linux-gnu make git python3 python3-venv
```

## Setup

Run everything from the repo root.

1. Clone with the submodules, which hold maspsx and the analysis tools:
   ```
   git clone --recursive https://github.com/FeverDreams420/die-hard-trilogy-decomp.git
   ```
   In an existing clone, `git submodule update --init` fetches them.
2. Install the Python tools into a virtual environment:
   ```
   python3 -m venv .venv
   .venv/bin/pip install -r requirements.txt
   ```
3. Get the Linux builds of `gcc-2.5.7-psx` (game code) and `gcc-2.6.3-psx` (PsyQ libraries) from the [decompals/old-gcc](https://github.com/decompals/old-gcc) releases (the project uses release 0.17). Unpack each into its own folder, so that you have `tools/gcc-2.5.7-psx/cc1` and `tools/gcc-2.6.3-psx/cc1`. The folders are git-ignored.
4. Extract your disc's files into `disc/` (git-ignored) and check them against the known hashes:
   ```
   .venv/bin/python tools/extract_disc.py "/path/to/Die Hard Trilogy (USA) (Rev 1) (Track 01).bin" disc
   (cd disc && sha1sum -c --quiet ../config/hashes.txt)
   ```
5. `bash tools/check-env.sh` tells you if anything is missing.

## Building

```
make split
make check
```

`make split` disassembles the original EXEs into `asm/`. Run it once after setup, and again whenever something in `config/` changes. `make check` compiles and links everything, then compares each rebuilt EXE with the original. It should print `OK` for `BOOT.EXE`, `DH1.EXE`, `DH2.EXE` and `DH3.EXE`. Add `-j4` to build faster.

## Layout

| Folder | Contents |
| --- | --- |
| `config/` | splat configs, `symbol_addrs.txt`, `hashes.txt` |
| `asm/` | splat output (generated, git-ignored) |
| `src/` | C sources, one folder per game; `src/dh1/` has a folder per module (`docs/tu-map.md`) |
| `include/` | game headers, in the same folders as the sources; `include/psyq/` for Sony SDK headers |
| `tools/` | maspsx, compilers, scripts |
| `docs/` | code map, findings, compiler notes |
| `disc/` | your extracted game files (git-ignored) |
| `build/` | build outputs (git-ignored) |
