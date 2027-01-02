<p align="center">
  <img src="docs/public/logo.png" alt="bnpm logo: a red blood drop holding a white package cube, circled by an orbit" width="260">
</p>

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
  a warm install is a few thousand symlinks: under 50 ms on six of our seven
  benchmark projects. The default
  layout hard-links every file into the project, which every bundler can read; that is
  close to Bun's default mode.
- **Competitive cold installs.** First installs are close to Bun, the fastest other tool. On vlt's
  suite bnpm led on Next.js and Babylon.js, Vue was a tie, and Bun led on the other four. See
  [benchmarks](docs/benchmarks.md).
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
bnpm pack && bnpm publish    # publish to the registry in .npmrc (experimental)
```

The full list, with the matching pnpm, Bun and npm commands, is in
[docs/commands.md](docs/commands.md). Configuration (`.npmrc`, environment variables,
layouts, minimum release age, trusted scripts) is in [docs/configuration.md](docs/configuration.md).

## Benchmarks

bnpm 0.4.4 on [vlt's benchmark suite](https://github.com/vltpkg/benchmarks): seven projects and
13 install scenarios, run by bnpm's author on AWS EC2 m7i-flex.large (2 vCPU, Ubuntu 24.04).
Average time, lower is faster:

| # | Tool | Average | Against npm |
|---|---|---|---|
| 1 | bnpm `--global-store` | 345 ms | 15.8× faster |
| 2 | bnpm | 596 ms | 9.1× faster |
| 3 | Bun | 679 ms | 8.0× faster |
| 4 | Deno | 821 ms | 6.6× faster |
| 5 | Aube | 932 ms | 5.8× faster |
| 6 | pnpm | 1.13 s | 4.8× faster |
| 7 | upm | 1.28 s | 4.3× faster |
| 8 | vlt | 1.37 s | 4.0× faster |
| 9 | Yarn 6 (rc) | 2.65 s | 2.1× faster |
| 10 | npm | 5.45 s | baseline |
| 11 | Yarn 4 | 6.04 s | 1.1× slower |
| 12 | Yarn 1 | 11.6 s | 2.1× slower |

- `--global-store` is opt-in, because some bundlers don't work with it.
- One very large project, Babylon.js, weighs heavily. Without it, the averages are 143 ms with
  `--global-store`, 174 ms by default and 236 ms for Bun.
- Bun is still faster at adding and removing packages, and at first installs on three of the
  seven projects.

The tool itself is small: bnpm is a 1.9 MB binary that starts in about a millisecond, against
143 MB for Bun, 58 MB for pnpm 12 and 12.5 MB for npm plus Node.js (228 MB). See
[size of each tool](docs/benchmarks.md#size-of-each-tool).

[docs/benchmarks.md](docs/benchmarks.md) has every project and scenario, and
[bench/vlt/run5](bench/vlt/run5) has the raw results and a comparison with the previous run (bnpm 0.3.3). The older 0.3.1 results on ten starter apps are in
[docs/benchmarks-starter-apps.md](docs/benchmarks-starter-apps.md), and their harness is in [`bench/`](bench).

## How it works

bnpm is about 6,100 lines of Blood (plus 400 lines of tests) and a 1,500-line C layer that binds the operating system:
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

- `bnpm publish` is experimental: token-based only, with no `--otp`, `publishConfig`
  overrides, trusted publishing (OIDC), provenance or `publish -r` yet
  ([#50](https://github.com/kumarrishav/bnpm/issues/50)).
- No Windows support.
- Lifecycle scripts get the common `npm_*` variables, not npm's full `npm_config_*`
  environment.

Issues and pull requests are welcome: see [CONTRIBUTING.md](CONTRIBUTING.md), and report
security problems privately as described in [SECURITY.md](SECURITY.md). Changes are listed
in [CHANGELOG.md](CHANGELOG.md).

## License

MIT. See [LICENSE](LICENSE). bnpm includes [libdeflate](https://github.com/ebiggers/libdeflate)
(MIT); see [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
