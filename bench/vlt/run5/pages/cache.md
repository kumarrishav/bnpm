---
title: "Package managers — vltpkg/benchmarks with bnpm 0.4.4"
scenario: "cache"
---

1. [vltpkg/benchmarks with bnpm 0.4.4](README.md)
2. Package managers
3. cache

cache

# `bnpm (global store)` is fastest at 40ms, 328.5× faster than `npm`.

The package cache is warm. Nothing else is: no lockfile, no node_modules.

Mean install time across 7 fixtures, from the run of 2027-01-02 (run 5) on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

- Run: 2027-01-02 (run 5), one run (no trend window).
- Measured: mean install time across 7 fixtures, on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 40ms

bnpm (global store)

**Against npm**: 328.5×

faster, on the mean

**Fixtures won**: 7 / 7

where bnpm (global store) was fastest outright

**Spread**: 434.7×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added twice: its default layout (bnpm) and its opt-in global store (bnpm (global store), the same binary with --global-store); every result file is in bench/vlt/run5/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bnpm (global store) | bnpmgvs | 0.04 | 48.3% | 328.5× faster | 7/7 | 0.4.4, --global-store |
| 2 | aube | aube | 0.611 | 133.0% | 21.3× faster | 7/7 | 2.14.0 |
| 3 | bun | bun | 0.867 | 41.6% | 15.0× faster | 7/7 | 1.5.0 |
| 4 | bnpm | bnpm | 1.004 | 12.8% | 13.0× faster | 7/7 | 0.4.4 (Blood 0.0.30) |
| 5 | deno | deno | 1.039 | 41.0% | 12.5× faster | 7/7 | 2.9.10 |
| 6 | upm | upm | 1.144 | 12.9% | 11.4× faster | 7/7 | 1.5.1 |
| 7 | pnpm | pnpm | 1.308 | 12.8% | 10.0× faster | 7/7 | 12.31.0 |
| 8 | vlt | vlt | 1.322 | 3.7% | 9.8× faster | 7/7 | 1.10.1 |
| 9 | yarn (zpm) | zpm | 4.13 | 11.8% | 3.2× faster | 7/7 | 6.0.0-rc.20 |
| 10 | yarn (berry) | berry | 7.261 | 11.0% | 1.79× faster | 7/7 | 4.19.0 |
| 11 | npm | npm | 13.019 | 4.0% | baseline | 7/7 | 12.2.3 |
| 12 | yarn | yarn | 17.224 | 15.0% | 1.32× slower | 7/7 | 1.22.22 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 40ms | 328.5× faster |
| aube | 611ms | 21.3× faster |
| bun | 867ms | 15.0× faster |
| bnpm | 1s | 13.0× faster |
| deno | 1.04s | 12.5× faster |
| upm | 1.14s | 11.4× faster |
| pnpm | 1.31s | 10.0× faster |
| vlt | 1.32s | 9.8× faster |
| yarn (zpm) | 4.13s | 3.2× faster |
| yarn (berry) | 7.26s | 1.79× faster |
| npm | 13s | baseline |
| yarn | 17.2s | 1.32× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 14ms | 281.0× faster |
| bun | 70ms | 58.1× faster |
| bnpm | 72ms | 56.1× faster |
| deno | 173ms | 23.3× faster |
| aube | 175ms | 23.2× faster |
| pnpm | 375ms | 10.8× faster |
| upm | 383ms | 10.6× faster |
| vlt | 518ms | 7.8× faster |
| yarn (zpm) | 607ms | 6.7× faster |
| yarn (berry) | 2.21s | 1.84× faster |
| npm | 4.05s | baseline |
| yarn | 4.5s | 1.11× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 153ms | 320.6× faster |
| aube | 2.36s | 20.8× faster |
| upm | 4.54s | 10.8× faster |
| vlt | 4.88s | 10.1× faster |
| bun | 5.33s | 9.2× faster |
| deno | 5.45s | 9.0× faster |
| pnpm | 6.06s | 8.1× faster |
| bnpm | 6.31s | 7.8× faster |
| yarn (zpm) | 22.6s | 2.2× faster |
| yarn (berry) | 28.3s | 1.74× faster |
| npm | 49.2s | baseline |
| yarn | 70.3s | 1.43× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 46ms | 254.7× faster |
| bun | 316ms | 37.1× faster |
| bnpm | 342ms | 34.3× faster |
| deno | 576ms | 20.3× faster |
| aube | 637ms | 18.4× faster |
| pnpm | 1.16s | 10.1× faster |
| upm | 1.21s | 9.7× faster |
| vlt | 1.49s | 7.9× faster |
| yarn (zpm) | 1.9s | 6.2× faster |
| yarn (berry) | 7.39s | 1.59× faster |
| npm | 11.7s | baseline |
| yarn | 21.2s | 1.81× slower |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 15ms | 542.2× faster |
| bnpm | 111ms | 74.6× faster |
| bun | 131ms | 63.0× faster |
| aube | 399ms | 20.7× faster |
| deno | 406ms | 20.3× faster |
| pnpm | 468ms | 17.7× faster |
| upm | 502ms | 16.4× faster |
| vlt | 596ms | 13.9× faster |
| yarn (zpm) | 1.45s | 5.7× faster |
| yarn (berry) | 4.75s | 1.74× faster |
| npm | 8.26s | baseline |
| yarn | 10s | 1.21× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 23ms | 333.7× faster |
| bun | 92ms | 81.9× faster |
| bnpm | 94ms | 80.2× faster |
| deno | 288ms | 26.2× faster |
| aube | 291ms | 26.0× faster |
| pnpm | 514ms | 14.7× faster |
| upm | 666ms | 11.3× faster |
| vlt | 832ms | 9.1× faster |
| yarn (zpm) | 942ms | 8.0× faster |
| yarn (berry) | 3.39s | 2.2× faster |
| yarn | 6.03s | 1.25× faster |
| npm | 7.55s | baseline |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 6ms | 262.8× faster |
| bnpm | 14ms | 113.9× faster |
| bun | 18ms | 88.3× faster |
| deno | 61ms | 26.6× faster |
| aube | 92ms | 17.7× faster |
| pnpm | 112ms | 14.5× faster |
| upm | 159ms | 10.2× faster |
| vlt | 279ms | 5.9× faster |
| yarn (zpm) | 358ms | 4.6× faster |
| yarn (berry) | 1.16s | 1.40× faster |
| yarn | 1.39s | 1.17× faster |
| npm | 1.63s | baseline |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 19ms | 448.7× faster |
| bnpm | 86ms | 101.8× faster |
| bun | 114ms | 76.9× faster |
| deno | 314ms | 27.8× faster |
| aube | 324ms | 27.0× faster |
| pnpm | 466ms | 18.7× faster |
| upm | 539ms | 16.2× faster |
| vlt | 667ms | 13.1× faster |
| yarn (zpm) | 1.05s | 8.3× faster |
| yarn (berry) | 3.67s | 2.4× faster |
| yarn | 7.1s | 1.23× faster |
| npm | 8.73s | baseline |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 0.014 | 0.153 | 0.046 | 0.015 | 0.023 | 0.006 | 0.019 |
| aube | 0.175 | 2.363 | 0.637 | 0.399 | 0.291 | 0.092 | 0.324 |
| bun | 0.07 | 5.331 | 0.316 | 0.131 | 0.092 | 0.018 | 0.114 |
| bnpm | 0.072 | 6.306 | 0.342 | 0.111 | 0.094 | 0.014 | 0.086 |
| deno | 0.173 | 5.453 | 0.576 | 0.406 | 0.288 | 0.061 | 0.314 |
| upm | 0.383 | 4.544 | 1.213 | 0.502 | 0.666 | 0.159 | 0.539 |
| pnpm | 0.375 | 6.06 | 1.164 | 0.468 | 0.514 | 0.112 | 0.466 |
| vlt | 0.518 | 4.875 | 1.488 | 0.596 | 0.832 | 0.279 | 0.667 |
| yarn (zpm) | 0.607 | 22.596 | 1.903 | 1.452 | 0.942 | 0.358 | 1.049 |
| yarn (berry) | 2.205 | 28.259 | 7.39 | 4.75 | 3.391 | 1.16 | 3.669 |
| npm | 4.048 | 49.207 | 11.714 | 8.257 | 7.551 | 1.63 | 8.726 |
| yarn | 4.499 | 70.31 | 21.224 | 10.023 | 6.028 | 1.39 | 7.098 |

## Per-package install time

Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.

### Per-package time by tool

Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.

| Tool | Per package | Against npm |
| --- | --- | --- |
| bnpm (global store) | 0.1ms | 321.1× faster |
| bun | 0.7ms | 28.8× faster |
| bnpm | 0.7ms | 26.5× faster |
| aube | 1.0ms | 20.3× faster |
| deno | 1.2ms | 16.8× faster |
| pnpm | 1.6ms | 12.2× faster |
| upm | 1.7ms | 11.3× faster |
| vlt | 2.3ms | 8.5× faster |
| yarn (zpm) | 3.7ms | 5.3× faster |
| yarn (berry) | 11.1ms | 1.75× faster |
| npm | 19.5ms | baseline |
| yarn | 21.5ms | 1.10× slower |

### Per-package time data

Milliseconds per installed package, per fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 0.05 | 0.09 | 0.03 | 0.04 | 0.05 | 0.11 | 0.04 |
| aube | 0.63 | 1.45 | 0.47 | 1.12 | 0.65 | 1.65 | 0.75 |
| bun | 0.25 | 3.16 | 0.20 | 0.36 | 0.20 | 0.33 | 0.25 |
| bnpm | 0.26 | 3.66 | 0.25 | 0.31 | 0.22 | 0.26 | 0.20 |
| deno | 0.62 | 3.50 | 0.43 | 1.13 | 0.64 | 1.07 | 0.73 |
| upm | 1.38 | 2.77 | 0.90 | 1.42 | 1.52 | 2.85 | 1.24 |
| pnpm | 1.35 | 3.39 | 0.87 | 1.32 | 1.15 | 2.01 | 1.08 |
| vlt | 1.87 | 3.05 | 1.11 | 1.68 | 1.89 | 4.89 | 1.55 |
| yarn (zpm) | 2.20 | 8.01 | 1.23 | 4.00 | 1.95 | 6.17 | 2.32 |
| yarn (berry) | 7.99 | 14.88 | 5.38 | 13.12 | 7.59 | 20.72 | 8.23 |
| npm | 14.61 | 26.22 | 8.02 | 22.75 | 16.74 | 29.11 | 19.26 |
| yarn | 16.12 | 38.27 | 15.27 | 27.46 | 13.37 | 24.39 | 15.77 |

## Install footprint

### Package count

Packages each tool installed, counted from the installed tree after the run.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 277 | 1723 | 1341 | 355 | 437 | 56 | 433 |
| aube | 277 | 1624 | 1342 | 355 | 447 | 56 | 429 |
| bun | 277 | 1688 | 1595 | 363 | 465 | 56 | 447 |
| bnpm | 277 | 1723 | 1341 | 355 | 437 | 56 | 433 |
| deno | 280 | 1559 | 1338 | 359 | 449 | 57 | 430 |
| upm | 277 | 1640 | 1352 | 355 | 437 | 56 | 433 |
| pnpm | 277 | 1788 | 1341 | 355 | 446 | 56 | 431 |
| vlt | 277 | 1599 | 1345 | 355 | 440 | 57 | 430 |
| yarn (zpm) | 276 | 2822 | 1552 | 363 | 483 | 58 | 452 |
| yarn (berry) | 276 | 1899 | 1373 | 362 | 447 | 56 | 446 |
| npm | 277 | 1877 | 1461 | 363 | 451 | 56 | 453 |
| yarn | 279 | 1837 | 1390 | 365 | 451 | 57 | 450 |

## Caveats

- Total time is the measurement. Per-package time and relative-to-npm are derived from it.
- Hardware differs from benchmarks.vlt.io: 2-vCPU x86-64 EC2 machines here, 4-core arm64 GitHub runners there. Every tool ran on identical machines, so rankings compare; absolute times do not match the site.
- vlt ran against registry.npmjs.org like every other tool. Its published numbers use vlt's own registry, which needs vlt's token.
- bnpm (global store) is bnpm with --global-store: node_modules holds symlinks into a store shared by every project, like Aube's and vlt's defaults. It is opt-in in bnpm because some bundlers refuse files outside the project; bnpm (default) is what a user gets without configuration.
- In the cache scenario bnpm can reuse a resolution it cached for the same package.json within five minutes (its default behaviour, so it was left on).
- Six fixtures and the run test ran bnpm 0.4.3 on eight machines. Babylon.js was then run again, every tool, with bnpm 0.4.4 on seven machines (one to two scenarios each), and those results replace 0.4.3's. 0.4.4 changes only how workspace members are linked, and Babylon.js is the only workspace fixture. Each scenario's result comes from one machine.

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

- Raw results: bench/vlt/run5/results/<fixture>/<scenario>/benchmarks.json and package-count.json
- Suite: https://github.com/vltpkg/benchmarks at 23314b3c28e5b9509a59b5b3542dfb77279dd60f
- Patch adding bnpm to the suite: bench/vlt/run5/add-bnpm.pl
- Machine setup and run scripts: bench/vlt/run5/aws/
- Methodology: https://github.com/vltpkg/benchmarks/blob/main/docs/METHODOLOGY.md
- Site format reproduced from: https://benchmarks.vlt.io/package-managers/average.md

