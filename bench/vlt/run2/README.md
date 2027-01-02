# Run 2: bnpm 0.3.3 on vlt's benchmark suite

The second run of vlt's suite ([vltpkg/benchmarks](https://github.com/vltpkg/benchmarks) at
[23314b3](https://github.com/vltpkg/benchmarks/tree/23314b3c28e5b9509a59b5b3542dfb77279dd60f),
still its latest commit), done the same way as [run 1](https://github.com/kumarrishav/bnpm/tree/v0.4.3/bench/vlt):
- the same 7 fixtures;
- the 13 scenarios of the site's average;
- vlt's hyperfine settings, cleanup between runs and package counting;
- the site's arithmetic.

Changes from run 1:

- **bnpm 0.3.3** (tag [v0.3.3](https://github.com/kumarrishav/bnpm/releases/tag/v0.3.3), Blood
  0.0.26), with every fix run 1 found. It is one release, not a mix of commits.
- **bnpm (global store)**: the same binary with `--global-store`, as its own row. In this layout
  `node_modules` holds symlinks into a store shared by every project. Aube and vlt work this
  way by default. bnpm makes it opt-in because some bundlers refuse files outside the project.
  Plain **bnpm** is what a user gets without configuration.
- **Yarn 6 pinned to 6.0.0-rc.20**, the version vlt's workflow pins.
- The `run` scenario ran without Vite+, whose install failed in run 1 and stopped hyperfine.
- **No failed runs.** Every tool completed every scenario on every fixture.

Run: 2026-12-29, AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04), the same machine type
as run 1. Babylon.js was split over machines m2, m3 and m4. Helpers m9 and m10 took the remaining
scenarios from the other end, and each scenario's result comes from one machine. Pages in the
site's format are in [`pages/`](pages/), and every result file is in [`results/`](results/).

## Average: [`pages/average.md`](pages/average.md)

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bnpm (global store) | bnpmgvs | 0.315 | 33.2% | 15.8× faster | 7/7 | 0.3.3, --global-store |
| 2 | bnpm | bnpm | 0.494 | 50.0% | 10.1× faster | 7/7 | 0.3.3 (Blood 0.0.26) |
| 3 | bun | bun | 0.649 | 33.5% | 7.7× faster | 7/7 | 1.5.0 |
| 4 | deno | deno | 0.81 | 19.9% | 6.1× faster | 7/7 | 2.9.10 |
| 5 | aube | aube | 0.91 | 36.1% | 5.5× faster | 7/7 | 2.14.0 |
| 6 | pnpm | pnpm | 1.1 | 11.0% | 4.5× faster | 7/7 | 12.31.0 |
| 7 | upm | upm | 1.246 | 8.5% | 4.0× faster | 7/7 | 1.5.1 |
| 8 | vlt | vlt | 1.288 | 8.6% | 3.9× faster | 7/7 | 1.10.1 |
| 9 | yarn (zpm) | zpm | 2.478 | 15.0% | 2.0× faster | 7/7 | 6.0.0-rc.20 |
| 10 | npm | npm | 4.971 | 4.3% | baseline | 7/7 | 12.2.3 |
| 11 | yarn (berry) | berry | 5.758 | 7.0% | 1.16× slower | 7/7 | 4.19.0 |
| 12 | yarn | yarn | 11.137 | 7.3% | 2.2× slower | 7/7 | 1.22.22 |

**bnpm (global store)** and **bnpm** have the best and second-best averages. Bun is third.
The global-store row wins 41 of the 91 fixture/scenario cells, Bun 37 and bnpm 13.

Without the global-store row, scenario by scenario (mean over all seven fixtures):
- bnpm is fastest in 6 of the 13 scenarios: `clean`, `lockfile`, `node_modules` and the three
  `node_modules` warm cases.
- Aube is fastest in 3: `cache`, `cache+lockfile` and `ci`. Its default layout is a global store.
- Bun is fastest in 4: add and remove.

## bnpm from run 1 to run 2

Mean over the six fixtures bnpm completed in run 1 (Babylon.js excluded, because bnpm 0.3.1
failed it):

| Scenario | bnpm run 1 (0.3.1) | bnpm run 2 (0.3.3) | bnpm (global store) | Bun run 1 | Bun run 2 |
|---|---|---|---|---|---|
| clean | 1.11 s | 1.09 s | 1.01 s | 974 ms | 946 ms |
| cache | 113 ms | 106 ms | 19 ms | 116 ms | 112 ms |
| lockfile | 690 ms | 871 ms | 630 ms | 573 ms | 566 ms |
| node_modules | 1.04 s | 2 ms | 2 ms | 905 ms | 864 ms |
| cache+lockfile | 113 ms | 106 ms | 19 ms | 97 ms | 93 ms |
| cache+node_modules | 13 ms | 2 ms | 2 ms | 30 ms | 31 ms |
| lockfile+node_modules | 4 ms | 2 ms | 2 ms | 9 ms | 9 ms |
| cache+lockfile+node_modules | 4 ms | 2 ms | 2 ms | 9 ms | 9 ms |
| ci | 111 ms | 105 ms | 19 ms | 96 ms | 93 ms |
| add-singleton | 177 ms | 177 ms | 177 ms | 80 ms | 55 ms |
| remove-singleton | 14 ms | 15 ms | 16 ms | 11 ms | 11 ms |
| add-overlap | 162 ms | 136 ms | 145 ms | 78 ms | 71 ms |
| remove-overlap | 15 ms | 15 ms | 16 ms | 11 ms | 11 ms |

- **node_modules** (installed node_modules, no lockfile, no cache): 1.04 s down to 2 ms. bnpm
  now reads the lockfile it keeps in `node_modules/.bnpm/.state`, as npm and pnpm read theirs.
- **Babylon.js** installs now: 13 of 13 scenarios, against 0 in run 1. A monorepo no-op
  (`lockfile+node_modules`) takes 19 ms, against pnpm's 27 ms and Bun's 43 ms.
- **lockfile** looks slower (871 ms), but one Nuxt run stalled for 5.2 s on a download. bnpm's
  five runs there were 749, 705, 648, 863 and 5,165 ms. vlt's arithmetic uses the mean, so the
  stall counts; without it the six-fixture mean is about 690 ms, as in run 1.
- **add-singleton** did not move (177 ms). The incremental-linking gain measured on a laptop
  (about 20 ms) is small next to fetching the new package, where Bun is about three times
  quicker. This is the clearest remaining gap.

## Where bnpm still loses

- **Adding a package**: 177 vs 55 ms (`add-singleton`) and 136 vs 71 ms (`add-overlap`) against
  Bun, six-fixture mean. Most of the time goes to fetching the new package's metadata and
  tarball.
- **Warm installs with a lockfile in the default layout** (`cache+lockfile`, `ci`): 105-106 ms,
  against Bun's 93 ms and Aube's 68-81 ms (Aube's default is a global store), six-fixture
  mean. With `--global-store` bnpm takes 19 ms.
- **Occasional slow download**: the 5.2 s Nuxt run above. Bun's runs stayed within ±15 ms.
  Hedged or timed-out requests are worth trying.

## Script start-up (`run` fixture)

`<tool> run test`, 2 warmups and 5 runs (`results/run/run/benchmarks.json`):

| Tool | Mean |
| --- | --- |
| bnpm | 2.6 ms |
| bnpm (global store) | 2.7 ms |
| bun | 3.4 ms |
| aube | 6.2 ms |
| node | 6.2 ms |
| yarn (zpm) | 12.1 ms |
| pnpm | 14.2 ms |
| deno | 19.0 ms |
| upm | 46.1 ms |
| npm | 92.0 ms |
| vlt | 106.5 ms |
| yarn | 160.0 ms |
| turbo | 163.1 ms |
| yarn (berry) | 223.2 ms |
| nx | 755.4 ms |

## How it differs from benchmarks.vlt.io

| | benchmarks.vlt.io | This run |
| --- | --- | --- |
| Machine | GitHub `ubuntu-24.04-arm`, 4 cores, arm64 | EC2 m7i-flex.large, 2 vCPU, x86-64 |
| vlt's registry | vlt's own (needs vlt's token) | registry.npmjs.org, like every tool |
| Scenarios | 13 plus `ci+setup` (not in the average) | the 13 in the average |
| bnpm | not on the site | bnpm (default) and bnpm (global store), each its own row |

Absolute times differ from the site; rankings compare, because every tool ran on identical
machines. In the `cache` scenario bnpm can reuse a resolution it cached for the same
package.json within five minutes. That is its default, so it was left on. Run set up by bnpm's
author.

## Files

- [`pages/`](pages/): `average.md` plus one page per scenario, in the site's format.
- [`results/`](results/): `benchmarks.json`, `package-count.json` and `process-count.json` per
  fixture and scenario, plus `run/run`.
- [`add-bnpm.pl`](add-bnpm.pl): adds `bnpm` and `bnpmgvs` to a vltpkg/benchmarks checkout.
- [`aws/`](aws/): machine setup and runner, an example user-data script, and the watcher that
  terminates finished machines.
- [`tools/`](tools/): the merge, aggregate and page-generator scripts.
