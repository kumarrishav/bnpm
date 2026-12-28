# bnpm

**A fast, secure Node.js package manager, written in [Blood](https://github.com/anomalyco/blood).**

bnpm installs npm packages from a content-addressed store into an isolated (pnpm-style)
`node_modules` by default. It can also use a shared global virtual store, for the fastest
warm installs, or a hoisted (npm-style) layout. Integrity checks are strict, and dependency
scripts are blocked by default. It reads `package.json`, `.npmrc` and `pnpm-workspace.yaml`,
so existing projects work as they are.

```console
$ bnpm install
Packages: 336 (336 downloaded, 0 from store)
Done in 1003ms
$ rm -rf node_modules && bnpm install      # warm: everything is already in the store
Done in 18ms
```

- **Fast warm installs.** With `--global-store` (opt-in, like pnpm's global virtual store),
  a warm install is a few thousand symlinks: 10–30 ms on our benchmark projects. The default
  layout hard-links every file into the project, which every bundler can read; that is
  close to Bun's default mode.
- **Competitive cold installs.** Cold installs are close to Bun, the fastest other tool:
  bnpm leads on six of the ten projects without a lockfile, and its losses are mostly under
  100 ms. See [benchmarks](docs/benchmarks.md).
- **Secure by default.** HTTPS only. SHA-512 integrity is checked before anything is
  unpacked. Path-traversing tar entries are refused. Dependency lifecycle scripts run only
  for packages you trust. Registry tokens are sent only to their own registry.
- **Drop-in.** Supports workspaces, `--filter`, catalogs, overrides, patches, aliases,
  git and tarball dependencies, `audit`, `pack`, `publish`, `dlx`, a hoisted layout and a
  cross-platform lockfile. See [commands](docs/commands.md).

## Install

Prebuilt binaries are on the [releases page](https://github.com/kumarrishav/bnpm/releases).

```sh
curl -fsSL https://raw.githubusercontent.com/kumarrishav/bnpm/main/install.sh | sh
```

The installer puts `bnpm` in `~/.bnpm/bin`, or in `$BNPM_INSTALL` if set. Add that folder
to your `PATH`. Platforms:

| Platform | Binary | Runtime needs |
|---|---|---|
| macOS arm64 (Apple Silicon) | `bnpm-macos-arm64` | nothing extra (uses the system libcurl) |
| Linux x86-64 | `bnpm-linux-x64` | glibc 2.38+ (Ubuntu 24.04+, Debian 13, Fedora 39+), `libcurl4`, `libssl3`, `zlib` |
| Linux arm64 | `bnpm-linux-arm64` | glibc 2.38+, `libcurl4`, `libssl3`, `zlib` |

Node.js is needed only to run your project, not bnpm itself. On older Linux distributions, build from source.

### Build from source

```sh
curl -fsSL https://raw.githubusercontent.com/anomalyco/blood/HEAD/tools/install/install.sh | sh
git clone https://github.com/kumarrishav/bnpm && cd bnpm
blood build bnpm.main -o bnpm      # release build
blood test                         # unit, integrity and security tests
```

On Linux the build needs `clang`, `libcurl4-openssl-dev`, `libssl-dev` and `zlib1g-dev`.

## Use it

```sh
bnpm install                 # or: bnpm i, bnpm ci (frozen lockfile)
bnpm add react               # add a dependency; -D for devDependencies
bnpm remove lodash           # remove one
bnpm update --latest         # move ranges to the newest versions
bnpm run build               # run a script; also just: bnpm build
bnpm exec tsc --noEmit       # run a local binary
bnpm dlx cowsay hi           # run a package without adding it (also: bnpx)
bnpm -r run test             # every workspace member, in dependency order
bnpm --filter "@app/*" build # selected members
bnpm audit                   # known vulnerabilities in installed versions
bnpm why ms                  # why is a package installed
bnpm pack && bnpm publish    # publish to the registry in .npmrc
```

The full list, with the matching pnpm, Bun and npm commands, is in
[docs/commands.md](docs/commands.md). Configuration (`.npmrc`, environment variables,
layouts, minimum release age, trusted scripts) is in [docs/configuration.md](docs/configuration.md).

## Benchmarks

These were measured on AWS EC2 m7i-flex.large (2 vCPU, Ubuntu 24.04) with ten freshly
scaffolded projects, with bnpm 0.3.0. In 0.3.0 the global store was the default layout,
except for Next.js projects; it is now opt-in, so pass `--global-store` to reproduce these
numbers. The tools were run in turns, with medians over 3–5 rounds. Times are
in milliseconds.

bnpm was fastest in **34 of 50** cells. Each cell shows bnpm against the fastest of Bun, pnpm, Aube and npm, with the winner in bold.

| Project | Packages | Cold | Cold + lockfile | Warm | Warm + lockfile | No-op |
|---|---|---|---|---|---|---|
| Vite React | 173 | **718** vs 779 (Bun) | 350 vs **293** (Bun global store) | **13** vs 40 (Bun global store) | **12** vs 13 (Bun global store) | **4** vs 7 (Bun) |
| Next.js 15 | 331 | **1,938** vs 2,093 (Bun global store) | 1,923 vs **1,673** (Bun) | 139 vs **117** (Bun global store) | 138 vs **75** (Bun global store) | **5** vs 6 (Aube) |
| NestJS | 636 | 1,816 vs **1,705** (Bun) | 1,216 vs **1,158** (Bun) | **28** vs 71 (Bun global store) | **27** vs 37 (Bun global store) | **5** vs 12 (Bun) |
| Astro | 188 | 805 vs **738** (Bun) | 615 vs **548** (Bun) | **14** vs 31 (Bun global store) | **13** vs 21 (Bun global store) | **4** vs 7 (Bun) |
| SvelteKit | 52 | 1,105 vs **987** (Bun) | 906 vs **873** (Bun) | **646** vs 660 (Bun) | **638** vs 649 (Bun) | **4** vs 9 (Aube) |
| Angular | 503 | **1,668** vs 1,737 (Bun) | **883** vs 1,217 (Bun) | **26** vs 166 (Bun global store) | **26** vs 120 (Aube) | **6** vs 11 (Bun) |
| Vue | 336 | **1,165** vs 1,193 (Bun) | 687 vs **621** (Bun) | **19** vs 46 (Bun global store) | 18 vs **18** (Bun global store) | **4** vs 8 (Bun) |
| React Router | 185 | 734 vs **697** (Bun) | 414 vs **356** (Bun) | **12** vs 35 (Bun global store) | **12** vs 13 (Bun global store) | **4** vs 7 (Bun) |
| Docusaurus | 1176 | **2,703** vs 2,806 (Bun) | 1,973 vs **1,849** (Bun) | **47** vs 129 (Bun global store) | **47** vs 76 (Bun global store) | **8** vs 17 (pnpm) |
| Expo | 444 | **1,744** vs 1,910 (Bun) | 1,646 vs **1,642** (Bun) | **21** vs 126 (Bun global store) | **22** vs 115 (pnpm global store) | **5** vs 6 (Aube) |


The full tables, with CPU, memory and disk use and the method, are in
[docs/benchmarks.md](docs/benchmarks.md). The interactive report is
[bench/report.html](bench/report.html), and the harness is in [`bench/`](bench) if you want
to reproduce the numbers.

## How it works

bnpm is about 5,400 lines of Blood (plus 300 lines of tests) and a 1,300-line C layer that binds the operating system:
libcurl (HTTP/2 and TLS), libdeflate and zlib, SHA-512, and file-system calls.

1. **Resolution.** The resolver runs on the main thread and only ever waits for metadata.
   Packuments are scanned for version boundaries without fully parsing them, and only the
   version that gets picked is decoded. Exactly pinned release families
   (`@typescript-eslint/*`, `next`) fetch a few-KB version document instead of a
   packument that can be tens of MB.
2. **Downloads.** Tarballs start downloading while resolution is still running, over
   multiplexed HTTP/2. The largest ones start first.
3. **Extraction.** Workers verify SHA-512, inflate with libdeflate, and stream the tar
   entries through Blood's validating tar reader straight into the store.
4. **Linking.** By default each package is hard-linked (cloned on macOS) into
   `node_modules/.bnpm` as soon as it is unpacked, overlapped with the remaining downloads.
   A file listing saved at extraction lets the linker skip directory scans. With
   `--global-store`, packages live once in a global virtual store keyed by
   dependency-closure hash, and a warm install is just symlinks. That is opt-in because
   some bundlers, such as Turbopack, refuse files outside the project.
5. **No-op fast path.** When `node_modules` already matches the lockfile, `bnpm install`
   returns in a few milliseconds without starting a thread.

More in [docs/architecture.md](docs/architecture.md), and the security model in
[docs/security.md](docs/security.md).

## Status

bnpm is young, and so is Blood. It has been tested on macOS (arm64) and Linux (x86-64 and
arm64) with the projects above, a Turborepo monorepo, and the repository's own test suite.
Known gaps:

- No per-peer-dependency package variants.
- No provenance attestations on publish.
- No Windows support.
- Lifecycle scripts get the common `npm_*` variables, not npm's full `npm_config_*`
  environment.

Issues and pull requests are welcome.

## License

MIT. See [LICENSE](LICENSE). bnpm includes [libdeflate](https://github.com/ebiggers/libdeflate)
(MIT); see [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
