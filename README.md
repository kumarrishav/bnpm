# bnpm

**A fast, secure Node.js package manager, written in [Blood](https://github.com/anomalyco/blood).**

bnpm installs npm packages from a content-addressed store into an isolated (pnpm-style)
`node_modules` by default. It can also use a shared global virtual store, for the fastest
warm installs, or a hoisted (npm-style) layout. Integrity checks are strict, and dependency
scripts are blocked by default. It reads `package.json`, `.npmrc` and `pnpm-workspace.yaml`,
so existing projects work as they are.

> [!WARNING]
> **Experimental: not for production use.** bnpm is pre-release software, and so is
> [Blood](https://github.com/anomalyco/blood), the language it is written in: Blood's
> compiler, standard library and toolchain are early pre-alpha and change between
> releases. Neither has had a security audit. bnpm downloads and unpacks code from the
> internet and can run install scripts, so use it on projects and machines where a bug
> would not hurt you, and keep npm, pnpm or Bun for production builds and CI.

```console
$ bnpm install
Packages: 336 (336 downloaded, 0 from store)
Done in 1003ms
$ rm -rf node_modules && bnpm install --global-store   # warm, shared global store
Done in 18ms
```

- **Fast warm installs.** With `--global-store` (opt-in, like pnpm's global virtual store),
  a warm install is a few thousand symlinks: 10–30 ms on our benchmark projects. The default
  layout hard-links every file into the project, which every bundler can read; that is
  close to Bun's default mode.
- **Competitive cold installs.** Cold installs are close to Bun, the fastest other tool:
  bnpm leads clearly on Next.js and Vue, and most other differences are within run-to-run
  noise. See [benchmarks](docs/benchmarks.md).
- **Secure by default.** HTTPS, with plain HTTP only to this machine or hosts you list. SHA-512 integrity is checked before anything is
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
bnpm dlx cowsay hi           # run a package without adding it (also: bnpx, from install.sh)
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

These were measured with bnpm 0.3.1 on AWS EC2 m7i-flex.large (2 vCPU, Ubuntu 24.04),
using ten freshly scaffolded projects. The tools ran in turns, and each time is the median of
3–5 rounds, in milliseconds.

Against the other tools' default modes, bnpm's default layout was fastest in **22 of 50**
cells and within 100 ms in 15 more. With `--global-store`, bnpm was fastest in **36 of 50**
against every tool's fastest mode. Each cell below shows bnpm's default layout against the
fastest other tool in any mode, with the winner in bold.

| Project | Packages | Cold | Cold + lockfile | Warm | Warm + lockfile | No-op |
|---|---|---|---|---|---|---|
| Vite React | 173 | **806** vs 882 (Bun) | 317 vs **289** (Bun) | 45 vs **39** (Bun global store) | 45 vs **12** (Bun global store) | **4** vs 6 (Bun) |
| Next.js 15 | 331 | **1,920** vs 2,771 (Bun) | **1,630** vs 2,948 (Bun) | 131 vs **117** (Bun global store) | 131 vs **74** (Bun global store) | **5** vs 6 (Aube) |
| NestJS | 636 | 1,998 vs **1,498** (Bun) | 1,338 vs **1,088** (Bun) | 220 vs **71** (Bun global store) | 210 vs **37** (Bun global store) | **5** vs 12 (Bun) |
| Astro | 188 | 895 vs **760** (Bun) | 700 vs **571** (Bun) | 76 vs **29** (Bun global store) | 75 vs **20** (Bun global store) | **4** vs 6 (Bun global store) |
| SvelteKit | 52 | 1,054 vs **972** (Bun global store) | 879 vs **828** (Bun) | **623** vs 626 (Bun) | 626 vs **611** (Bun) | **3** vs 8 (Aube) |
| Angular | 503 | 1,861 vs **1,729** (Bun) | 1,295 vs **1,094** (Bun) | 246 vs **155** (Bun global store) | 235 vs **117** (Aube) | **6** vs 11 (Bun) |
| Vue | 336 | **1,079** vs 1,174 (Bun) | 819 vs **680** (Bun) | 79 vs **46** (Bun global store) | 79 vs **18** (Bun global store) | **5** vs 8 (Bun) |
| React Router | 185 | 833 vs **785** (Bun) | 447 vs **365** (Bun) | 50 vs **34** (Bun global store) | 49 vs **14** (Bun global store) | **4** vs 7 (Bun) |
| Docusaurus | 1176 | 4,342 vs **2,966** (Bun) | 2,937 vs **1,849** (Bun) | 279 vs **144** (Bun global store) | 287 vs **78** (Bun global store) | **8** vs 17 (pnpm global store) |
| Expo | 444 | 2,173 vs **2,126** (Bun) | 1,807 vs **1,698** (Bun) | 308 vs **124** (Bun global store) | 211 vs **100** (Bun global store) | **5** vs 6 (Aube) |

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

**Experimental: not for production use.** bnpm and Blood are both pre-release and unaudited
(see the warning at the top). bnpm has been tested on macOS (arm64) and Linux (x86-64 and
arm64) with the projects above, large real-world dependency trees, a Turborepo monorepo,
and the repository's own test suite. That is not the same as years of production use.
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
