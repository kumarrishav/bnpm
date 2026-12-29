# Contributing to bnpm

Thanks for helping. bnpm aims to be the fastest npm-compatible package manager without
giving up correctness or security, so every change is judged on all three.

bnpm is pre-release. Breaking changes (CLI flags, lockfile contents, store layout) are
allowed until 1.0.0, but each one goes in [CHANGELOG.md](CHANGELOG.md) under
**Breaking**. Format versions such as `lockfileVersion` change only in a deliberate,
maintainer-approved bump.

## Setup

1. Install [Blood](https://github.com/anomalyco/blood) at the version CI uses (see
   `.github/workflows/ci.yml`, currently 0.0.26) and put `~/.blood/bin` on your `PATH`.
2. On Linux, also install `clang`, `lld`, `libcurl4-openssl-dev`, `libssl-dev` and
   `zlib1g-dev`. macOS needs only the Xcode command-line tools.
3. Fetch Blood dependencies and build:

   ```sh
   blood pkg fetch
   blood build bnpm.main -o bnpm
   ./bnpm --version
   ```

## Before you open a pull request

```sh
blood check          # type and effect checks
blood test           # unit tests
blood lint           # no new warnings (CI compares against .github/lint-baseline.txt)
tests/e2e.sh ./bnpm  # end-to-end installs against the public registry
```

Then:

- Keep one topic per pull request and describe what changed and how you checked it.
- Add or update a test. A bug fix comes with a test that fails without it.
- Update the docs site (`docs/`) and `CHANGELOG.md` (under **Unreleased**) when behaviour
  a user can see changes. The site is published when a release is published, so
  docs merged now go live with the next version.

## Rules the project holds to

- **No package-name special cases.** Behaviour never depends on a package being called
  `next`, `esbuild` or anything else. If a package needs different handling, find the
  general rule, or put the behaviour behind a flag or setting that applies to any package.
- **Speed claims need numbers.** A change meant to make bnpm faster, or one that touches the
  install pipeline, needs before/after medians from `bench/bench.mjs` (see
  [bench/README.md](bench/README.md)), run interleaved on the same machine. Laptop and
  home-network runs are noisy: differences under about 10% need a quiet cloud machine.
- **Security-sensitive code needs a test.** Changes to extraction, integrity checks, the
  network layer, tokens or lifecycle scripts need a test under `src/store/` (see
  `security_tests.blood`) or next to the code they change. Read
  [docs/security.md](docs/security.md) first.
- **Policy lives in Blood.** `native/bnpm.c` only binds operating-system facilities
  (libcurl, hashing, inflate, file and process calls). Decisions such as what to download,
  what to trust and where to write belong in Blood.
- **Errors are not dropped silently.** Use `?` or report the failure. Cleanup that may fail
  harmlessly (removing a temp folder) goes through `best_effort`, which says so.

## Where things live

See [docs/architecture.md](docs/architecture.md) for the install pipeline. In short:

| Path | What it holds |
|---|---|
| `src/main.blood` | Entry point and command dispatch |
| `src/cli/` | Argument parsing, help text, settings from the environment and `.npmrc` |
| `src/commands/` | One file per group of commands (install, run, publish, patch, audit, info, store) |
| `src/project/` | Project root, workspaces and `--filter` selection |
| `src/install/` | Resolver, metadata requests, fetch pipeline and extraction workers |
| `src/registry/` | Packument parsing, version picking, metadata cache, `.npmrc` |
| `src/store/` | Integrity checks, extraction into the content-addressed store, global store |
| `src/link/` | `node_modules` layouts (isolated, project-local, hoisted) |
| `src/lockfile/` | `bnpm-lock.json` |
| `src/manifest/`, `src/semver/`, `src/pack/` | `package.json` edits, semver ranges, `bnpm pack` |
| `src/sys/` | Declarations of the C functions |
| `native/` | The C layer and vendored libdeflate |
| `tests/` | End-to-end, sanitizer, lint and version scripts; tarball fixtures |
| `perf/` | Opt-in micro-benchmarks (`BNPM_PERF_*` variables) |
| `bench/` | Benchmark harness and published results |
| `docs/` | The documentation site (VitePress) |

Unit tests sit next to the code as `*_tests.blood` files in the same namespace.

## Releasing (maintainers)

1. Open a pull request that bumps the version in `package.blood`, `src/version.blood` and
   `native/version.h` (CI checks they agree) and moves **Unreleased** in `CHANGELOG.md`
   under a `## <version> — <date>` heading.
2. Merging it runs `.github/workflows/release.yml`: a draft release with that changelog
   section as notes; Linux x64, Linux arm64 and macOS arm64 binaries, each tested (unit +
   e2e) and attached; a combined `SHA256SUMS`. Only when every platform succeeded is the
   release published (creating the tag) and the docs site deployed. Until then installs get
   the previous release. If a build fails, fix it and run the workflow again by hand.

## Reporting bugs and security issues

- Bugs and speed reports: open an issue using one of the templates.
- Security vulnerabilities: report privately, see [SECURITY.md](SECURITY.md).

Everyone taking part follows the [code of conduct](CODE_OF_CONDUCT.md).
