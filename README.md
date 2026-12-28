# bnpm

**A fast, secure Node.js package manager, written in [Blood](https://github.com/anomalyco/blood).**

bnpm installs npm packages with a content-addressed global store, an isolated
(pnpm-style) or hoisted (npm-style) `node_modules`, strict integrity checks and blocked
dependency scripts by default. It reads `package.json`, `.npmrc` and `pnpm-workspace.yaml`,
so existing projects work as they are.

```console
$ bnpm install
Packages: 336 (336 downloaded, 0 from store)
Done in 1003ms
$ rm -rf node_modules && bnpm install      # warm: everything is already in the store
Done in 18ms
```

- **Fast warm installs.** Fastest in every warm and no-op scenario we measured, usually by
  several times. One exception: on Next.js, Bun's opt-in global store is faster, and it
  fails Next.js 16 builds.
- **Competitive cold installs.** On cold installs bnpm is within about 100 ms of Bun, the
  fastest other tool, and ahead on some projects. See [benchmarks](docs/benchmarks.md).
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
| Linux x86-64 (glibc) | `bnpm-linux-x64` | `libcurl4`, `libssl3`, `zlib` (installed on most distributions) |
| Linux arm64 (glibc) | `bnpm-linux-arm64` | `libcurl4`, `libssl3`, `zlib` |

Node.js is needed only to run your project, not bnpm itself.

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
scaffolded projects. The tools were run in turns, with medians over 3–5 rounds. Times are
in milliseconds.

BENCH_SUMMARY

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
4. **Linking.** The global virtual store holds one directory per package and
   dependency-closure hash, so a warm install is just symlinks. Next.js projects get a
   project-local layout instead, because Turbopack only bundles files that really live
   inside the project.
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
