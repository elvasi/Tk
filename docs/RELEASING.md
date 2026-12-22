# Releasing Tk

Honest state: **no GitHub Release is published yet.** The `release/`
folder in git contains only `RELEASE_NOTES.md` and `SHA256SUMS.txt`.
The driver binaries (`tk-linux`, `tk-windows.exe`, `tk-mac.mac`) are
prepared locally and are not committed, because the upload path used
so far only sends UTF-8 text files. Until a Release is published, a
fresh clone must build from source (see below); download links that
assume a published Release will not work yet.

## Build from a fresh clone (works today)

```sh
make            # C bootstrap 0.7.0 -> build/tk (reference only)
make bootstrap  # Tk driver builds itself: build/tk_stage1 == build/tk_stage2
./build/tk_stage1 --version
./build/tk_stage1 run examples/hello.tk
```

`make` alone does not give you the Tk-written driver; it gives the
old C bootstrap with the old `-o name.tke` build syntax. The driver
(`build/tk_stage1`, or a release `tk`) uses positional output:
`tk build hello.tk [output]`.

## Prepare the release pack (maintainer, local)

```sh
make bootstrap
sh tools/release.sh
```

That writes `release/tk`, `release/tk-linux`,
`release/tk-windows.exe`, `release/tk-mac.mac` and refreshes
`release/SHA256SUMS.txt`. Update `release/RELEASE_NOTES.md` for the
checkpoint first, and check the pack:

```sh
./release/tk-linux --version
./release/tk-linux run examples/hello.tk
cd release && sha256sum -c SHA256SUMS.txt
```

Windows and macOS binaries are cross-built by the Tk driver from
Linux. Windows programs have run on a real laptop; the macOS binary
has not run on a Mac yet. Say so in the release notes.

## Publish (manual step)

Publishing is done by the maintainer in the GitHub web UI; the
automation used for code uploads cannot create a Release or attach
binaries.

1. GitHub repository -> Releases -> Draft a new release.
2. Tag: the checkpoint version, for example `v0.9.165`.
3. Title: `Tk v0.9.165 research preview`.
4. Paste `release/RELEASE_NOTES.md` as the description.
5. Attach `tk-linux`, `tk-windows.exe`, `tk-mac.mac` and
   `SHA256SUMS.txt` from `release/`.
6. Publish, then verify the download on a clean machine:
   `chmod +x tk-linux && ./tk-linux run examples/hello.tk`
   (examples come from the repository clone, not the Release).

After the first published Release, `tools/build_no_c.sh` works on a
fresh clone once the matching binary is downloaded into `release/`,
and the README quick start can drop its "when published" wording.
