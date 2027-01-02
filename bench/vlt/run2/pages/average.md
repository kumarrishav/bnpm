---
title: "Package managers — vltpkg/benchmarks with bnpm 0.3.3"
scenario: "average"
---

1. [vltpkg/benchmarks with bnpm 0.3.3](README.md)
2. Package managers
3. average

average

- derived
- mean of 13 scenarios

# `bnpm (global store)` is fastest at 315ms, 15.8× faster than `npm`.

Every tool across all of this benchmark's scenarios at once.

Mean install time across 7 fixtures, averaged over 13 scenarios, from the run of 2026-12-29 (run 2) on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

Mean of: clean, cache, lockfile, node_modules, cache+lockfile, cache+node_modules, lockfile+node_modules, cache+lockfile+node_modules, ci, add-singleton, remove-singleton, add-overlap, remove-overlap.

- Run: 2026-12-29 (run 2), one run (no trend window).
- Measured: mean install time across 7 fixtures, averaged over 13 scenarios (derived, not measured), on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 315ms

bnpm (global store)

**Against npm**: 15.8×

faster, on the mean

**Fixtures won**: 6 / 7

where bnpm (global store) was fastest outright

**Spread**: 35.4×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added twice: its default layout (bnpm) and its opt-in global store (bnpm (global store), the same binary with --global-store); every result file is in bench/vlt/run2/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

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

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 315ms | 15.8× faster |
| bnpm | 494ms | 10.1× faster |
| bun | 649ms | 7.7× faster |
| deno | 810ms | 6.1× faster |
| aube | 910ms | 5.5× faster |
| pnpm | 1.1s | 4.5× faster |
| upm | 1.25s | 4.0× faster |
| vlt | 1.29s | 3.9× faster |
| yarn (zpm) | 2.48s | 2.0× faster |
| npm | 4.97s | baseline |
| yarn (berry) | 5.76s | 1.16× slower |
| yarn | 11.1s | 2.2× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 127ms | 17.4× faster |
| bnpm | 140ms | 15.8× faster |
| bun | 164ms | 13.4× faster |
| deno | 315ms | 7.0× faster |
| pnpm | 336ms | 6.6× faster |
| aube | 345ms | 6.4× faster |
| yarn (zpm) | 546ms | 4.0× faster |
| upm | 552ms | 4.0× faster |
| vlt | 641ms | 3.4× faster |
| yarn (berry) | 2.06s | 1.07× faster |
| npm | 2.2s | baseline |
| yarn | 4.3s | 1.95× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 1.25s | 13.2× faster |
| bnpm | 2.24s | 7.4× faster |
| deno | 2.98s | 5.5× faster |
| bun | 3.22s | 5.1× faster |
| aube | 3.83s | 4.3× faster |
| vlt | 4.01s | 4.1× faster |
| upm | 4.33s | 3.8× faster |
| pnpm | 4.69s | 3.5× faster |
| yarn (zpm) | 11.2s | 1.48× faster |
| npm | 16.5s | baseline |
| yarn (berry) | 20.5s | 1.24× slower |
| yarn | 41.1s | 2.5× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 257ms | 20.8× faster |
| bnpm | 348ms | 15.4× faster |
| bun | 375ms | 14.3× faster |
| deno | 652ms | 8.2× faster |
| aube | 748ms | 7.2× faster |
| pnpm | 864ms | 6.2× faster |
| upm | 1.42s | 3.8× faster |
| yarn (zpm) | 1.43s | 3.8× faster |
| vlt | 1.46s | 3.7× faster |
| npm | 5.36s | baseline |
| yarn (berry) | 5.46s | 1.02× slower |
| yarn | 11.4s | 2.1× slower |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 196ms | 18.6× faster |
| bnpm | 232ms | 15.7× faster |
| bun | 317ms | 11.5× faster |
| aube | 424ms | 8.6× faster |
| pnpm | 694ms | 5.3× faster |
| deno | 717ms | 5.1× faster |
| upm | 866ms | 4.2× faster |
| vlt | 881ms | 4.1× faster |
| yarn (zpm) | 1.82s | 2.0× faster |
| npm | 3.65s | baseline |
| yarn (berry) | 5.04s | 1.38× slower |
| yarn | 8.85s | 2.4× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 150ms | 20.0× faster |
| bun | 186ms | 16.2× faster |
| bnpm | 248ms | 12.2× faster |
| deno | 387ms | 7.8× faster |
| aube | 434ms | 6.9× faster |
| pnpm | 450ms | 6.7× faster |
| upm | 655ms | 4.6× faster |
| yarn (zpm) | 807ms | 3.7× faster |
| vlt | 833ms | 3.6× faster |
| yarn (berry) | 2.76s | 1.09× faster |
| npm | 3.01s | baseline |
| yarn | 5.98s | 1.99× slower |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 78ms | 13.7× faster |
| bnpm (global store) | 80ms | 13.3× faster |
| bnpm | 87ms | 12.3× faster |
| deno | 174ms | 6.2× faster |
| aube | 188ms | 5.7× faster |
| pnpm | 192ms | 5.6× faster |
| upm | 282ms | 3.8× faster |
| vlt | 401ms | 2.7× faster |
| yarn (zpm) | 468ms | 2.3× faster |
| npm | 1.07s | baseline |
| yarn (berry) | 1.44s | 1.35× slower |
| yarn | 1.54s | 1.44× slower |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 142ms | 20.9× faster |
| bnpm | 160ms | 18.6× faster |
| bun | 205ms | 14.5× faster |
| aube | 398ms | 7.5× faster |
| deno | 439ms | 6.8× faster |
| pnpm | 471ms | 6.3× faster |
| upm | 622ms | 4.8× faster |
| vlt | 787ms | 3.8× faster |
| yarn (zpm) | 1.08s | 2.8× faster |
| npm | 2.98s | baseline |
| yarn (berry) | 3.08s | 1.04× slower |
| yarn | 4.82s | 1.62× slower |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 0.127 | 1.249 | 0.257 | 0.196 | 0.15 | 0.08 | 0.142 |
| bnpm | 0.14 | 2.241 | 0.348 | 0.232 | 0.248 | 0.087 | 0.16 |
| bun | 0.164 | 3.218 | 0.375 | 0.317 | 0.186 | 0.078 | 0.205 |
| deno | 0.315 | 2.983 | 0.652 | 0.717 | 0.387 | 0.174 | 0.439 |
| aube | 0.345 | 3.831 | 0.748 | 0.424 | 0.434 | 0.188 | 0.398 |
| pnpm | 0.336 | 4.691 | 0.864 | 0.694 | 0.45 | 0.192 | 0.471 |
| upm | 0.552 | 4.325 | 1.422 | 0.866 | 0.655 | 0.282 | 0.622 |
| vlt | 0.641 | 4.008 | 1.464 | 0.881 | 0.833 | 0.401 | 0.787 |
| yarn (zpm) | 0.546 | 11.201 | 1.429 | 1.819 | 0.807 | 0.468 | 1.077 |
| npm | 2.203 | 16.524 | 5.364 | 3.647 | 3.009 | 1.071 | 2.976 |
| yarn (berry) | 2.056 | 20.471 | 5.461 | 5.035 | 2.757 | 1.441 | 3.083 |
| yarn | 4.296 | 41.084 | 11.381 | 8.855 | 5.98 | 1.545 | 4.82 |

## Caveats

- Total time is the measurement. Per-package time and relative-to-npm are derived from it.
- Hardware differs from benchmarks.vlt.io: 2-vCPU x86-64 EC2 machines here, 4-core arm64 GitHub runners there. Every tool ran on identical machines, so rankings compare; absolute times do not match the site.
- vlt ran against registry.npmjs.org like every other tool. Its published numbers use vlt's own registry, which needs vlt's token.
- bnpm (global store) is bnpm with --global-store: node_modules holds symlinks into a store shared by every project, like Aube's and vlt's defaults. It is opt-in in bnpm because some bundlers refuse files outside the project; bnpm (default) is what a user gets without configuration.
- In the cache scenario bnpm can reuse a resolution it cached for the same package.json within five minutes (its default behaviour, so it was left on).
- Babylon.js scenarios were split across machines m2, m3 and m4 (same image, commits and versions); each scenario's result comes from one machine.

## Method

Each tool is configured to behave as much like its peers as possible, but standardisation has limits: tools differ in what they install by default, and in which security checks and validations they run. So the suite counts the packages each tool actually installed, after installation, and both figures are published: total install time, and time per package. Every timed command runs with install scripts disabled. hyperfine runs 2 warmups and 5 timed runs per tool (1 and 3 on Large and Babylon.js); between runs the suite's clean-helpers.sh resets the cache, lockfiles and node_modules to the scenario's starting state.

## Environment

- Machine: AWS EC2 `m7i-flex.large`, region us-east-2
- VM: `Linux (Ubuntu 24.04)`, kernel 7.0
- Architecture: `x86_64`
- Processor (CPU): `2 vCPU`
- Memory (RAM): `8 GB`
- Storage: `60 GB gp3`
- Node.js `v26.15.1`, hyperfine `1.19.0`

## Data & source

- Raw results: bench/vlt/run2/results/<fixture>/<scenario>/benchmarks.json and package-count.json
- Suite: https://github.com/vltpkg/benchmarks at 23314b3c28e5b9509a59b5b3542dfb77279dd60f
- Patch adding bnpm to the suite: bench/vlt/run2/add-bnpm.pl
- Machine setup and run scripts: bench/vlt/run2/aws/
- Methodology: https://github.com/vltpkg/benchmarks/blob/main/docs/METHODOLOGY.md
- Site format reproduced from: https://benchmarks.vlt.io/package-managers/average.md

