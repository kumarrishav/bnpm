---
title: "Package managers — vltpkg/benchmarks with bnpm 0.3.3"
scenario: "remove-singleton"
---

1. [vltpkg/benchmarks with bnpm 0.3.3](README.md)
2. Package managers
3. remove-singleton

remove-singleton

# `bun` is fastest at 16ms, 42.6× faster than `npm`.

Remove that zero-dependency package again from an installed project that has it.

Mean install time across 7 fixtures, from the run of 2026-12-29 (run 2) on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

- Run: 2026-12-29 (run 2), one run (no trend window).
- Measured: mean install time across 7 fixtures, on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 16ms

bun

**Against npm**: 42.6×

faster, on the mean

**Fixtures won**: 7 / 7

where bun was fastest outright

**Spread**: 121.2×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added twice: its default layout (bnpm) and its opt-in global store (bnpm (global store), the same binary with --global-store); every result file is in bench/vlt/run2/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bun | bun | 0.016 | 17.0% | 42.6× faster | 7/7 | 1.5.0 |
| 2 | bnpm | bnpm | 0.021 | 1.6% | 32.4× faster | 7/7 | 0.3.3 (Blood 0.0.26) |
| 3 | bnpm (global store) | bnpmgvs | 0.029 | 58.8% | 23.4× faster | 7/7 | 0.3.3, --global-store |
| 4 | aube | aube | 0.095 | 104.7% | 7.2× faster | 7/7 | 2.14.0 |
| 5 | deno | deno | 0.27 | 99.6% | 2.5× faster | 7/7 | 2.9.10 |
| 6 | yarn (zpm) | zpm | 0.406 | 6.8% | 1.68× faster | 7/7 | 6.0.0-rc.20 |
| 7 | vlt | vlt | 0.493 | 5.1% | 1.39× faster | 7/7 | 1.10.1 |
| 8 | pnpm | pnpm | 0.54 | 10.3% | 1.27× faster | 7/7 | 12.31.0 |
| 9 | upm | upm | 0.637 | 5.0% | 1.07× faster | 7/7 | 1.5.1 |
| 10 | npm | npm | 0.685 | 2.6% | baseline | 7/7 | 12.2.3 |
| 11 | yarn (berry) | berry | 1.228 | 0.9% | 1.79× slower | 7/7 | 4.19.0 |
| 12 | yarn | yarn | 1.95 | 0.8% | 2.8× slower | 7/7 | 1.22.22 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 16ms | 42.6× faster |
| bnpm | 21ms | 32.4× faster |
| bnpm (global store) | 29ms | 23.4× faster |
| aube | 95ms | 7.2× faster |
| deno | 270ms | 2.5× faster |
| yarn (zpm) | 406ms | 1.68× faster |
| vlt | 493ms | 1.39× faster |
| pnpm | 540ms | 1.27× faster |
| upm | 637ms | 1.07× faster |
| npm | 685ms | baseline |
| yarn (berry) | 1.23s | 1.79× slower |
| yarn | 1.95s | 2.8× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 8ms | 51.8× faster |
| bnpm | 12ms | 35.8× faster |
| bnpm (global store) | 13ms | 33.5× faster |
| aube | 43ms | 10.1× faster |
| deno | 88ms | 4.9× faster |
| pnpm | 99ms | 4.4× faster |
| yarn (zpm) | 117ms | 3.7× faster |
| upm | 308ms | 1.41× faster |
| vlt | 309ms | 1.41× faster |
| npm | 435ms | baseline |
| yarn (berry) | 668ms | 1.53× slower |
| yarn | 822ms | 1.89× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 48ms | 35.3× faster |
| bnpm | 59ms | 29.1× faster |
| bnpm (global store) | 107ms | 16.0× faster |
| aube | 351ms | 4.9× faster |
| deno | 1s | 1.71× faster |
| vlt | 1.06s | 1.62× faster |
| yarn (zpm) | 1.25s | 1.37× faster |
| npm | 1.71s | baseline |
| upm | 2.02s | 1.18× slower |
| pnpm | 2.87s | 1.68× slower |
| yarn (berry) | 3.18s | 1.86× slower |
| yarn | 6.97s | 4.1× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 21ms | 40.2× faster |
| bnpm | 29ms | 28.7× faster |
| bnpm (global store) | 34ms | 24.7× faster |
| aube | 94ms | 8.9× faster |
| deno | 169ms | 5.0× faster |
| pnpm | 247ms | 3.4× faster |
| yarn (zpm) | 340ms | 2.5× faster |
| vlt | 681ms | 1.24× faster |
| npm | 842ms | baseline |
| upm | 848ms | 1.01× slower |
| yarn (berry) | 1.49s | 1.77× slower |
| yarn | 2.22s | 2.6× slower |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 9ms | 49.0× faster |
| bnpm | 13ms | 36.2× faster |
| bnpm (global store) | 13ms | 34.4× faster |
| aube | 38ms | 12.2× faster |
| pnpm | 141ms | 3.3× faster |
| deno | 262ms | 1.76× faster |
| vlt | 349ms | 1.32× faster |
| upm | 434ms | 1.06× faster |
| npm | 462ms | baseline |
| yarn (zpm) | 584ms | 1.26× slower |
| yarn (berry) | 1.01s | 2.2× slower |
| yarn | 1.14s | 2.5× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 11ms | 51.8× faster |
| bnpm | 15ms | 37.5× faster |
| bnpm (global store) | 16ms | 34.7× faster |
| aube | 55ms | 10.4× faster |
| deno | 139ms | 4.1× faster |
| yarn (zpm) | 199ms | 2.8× faster |
| pnpm | 258ms | 2.2× faster |
| upm | 379ms | 1.50× faster |
| vlt | 475ms | 1.20× faster |
| npm | 567ms | baseline |
| yarn (berry) | 829ms | 1.46× slower |
| yarn | 1.14s | 2.0× slower |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 5ms | 56.4× faster |
| bnpm | 7ms | 44.7× faster |
| bnpm (global store) | 7ms | 41.7× faster |
| aube | 27ms | 11.1× faster |
| pnpm | 54ms | 5.6× faster |
| deno | 57ms | 5.2× faster |
| yarn (zpm) | 148ms | 2.0× faster |
| upm | 150ms | 1.99× faster |
| vlt | 217ms | 1.37× faster |
| npm | 298ms | baseline |
| yarn | 387ms | 1.30× slower |
| yarn (berry) | 524ms | 1.76× slower |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 9ms | 52.2× faster |
| bnpm | 13ms | 36.6× faster |
| bnpm (global store) | 14ms | 34.1× faster |
| aube | 58ms | 8.2× faster |
| pnpm | 109ms | 4.4× faster |
| deno | 175ms | 2.7× faster |
| yarn (zpm) | 210ms | 2.3× faster |
| upm | 323ms | 1.48× faster |
| vlt | 365ms | 1.31× faster |
| npm | 479ms | baseline |
| yarn (berry) | 888ms | 1.86× slower |
| yarn | 975ms | 2.0× slower |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 0.008 | 0.048 | 0.021 | 0.009 | 0.011 | 0.005 | 0.009 |
| bnpm | 0.012 | 0.059 | 0.029 | 0.013 | 0.015 | 0.007 | 0.013 |
| bnpm (global store) | 0.013 | 0.107 | 0.034 | 0.013 | 0.016 | 0.007 | 0.014 |
| aube | 0.043 | 0.351 | 0.094 | 0.038 | 0.055 | 0.027 | 0.058 |
| deno | 0.088 | 1 | 0.169 | 0.262 | 0.139 | 0.057 | 0.175 |
| yarn (zpm) | 0.117 | 1.246 | 0.34 | 0.584 | 0.199 | 0.148 | 0.21 |
| vlt | 0.309 | 1.055 | 0.681 | 0.349 | 0.475 | 0.217 | 0.365 |
| pnpm | 0.099 | 2.872 | 0.247 | 0.141 | 0.258 | 0.054 | 0.109 |
| upm | 0.308 | 2.018 | 0.848 | 0.434 | 0.379 | 0.15 | 0.323 |
| npm | 0.435 | 1.709 | 0.842 | 0.462 | 0.567 | 0.298 | 0.479 |
| yarn (berry) | 0.668 | 3.183 | 1.494 | 1.013 | 0.829 | 0.524 | 0.888 |
| yarn | 0.822 | 6.974 | 2.218 | 1.136 | 1.135 | 0.387 | 0.975 |

## Per-package install time

Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.

### Per-package time by tool

Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.

| Tool | Per package | Against npm |
| --- | --- | --- |
| bun | 0.0ms | 50.5× faster |
| bnpm | 0.0ms | 37.1× faster |
| bnpm (global store) | 0.1ms | 32.0× faster |
| aube | 0.2ms | 9.3× faster |
| deno | 0.5ms | 3.4× faster |
| pnpm | 0.6ms | 2.7× faster |
| yarn (zpm) | 0.9ms | 1.95× faster |
| upm | 1.2ms | 1.40× faster |
| vlt | 1.3ms | 1.32× faster |
| npm | 1.7ms | baseline |
| yarn (berry) | 3.0ms | 1.77× slower |
| yarn | 3.2ms | 1.93× slower |

### Per-package time data

Milliseconds per installed package, per fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 0.03 | 0.03 | 0.01 | 0.03 | 0.02 | 0.09 | 0.02 |
| bnpm | 0.04 | 0.04 | 0.02 | 0.04 | 0.03 | 0.11 | 0.03 |
| bnpm (global store) | 0.05 | 0.07 | 0.03 | 0.04 | 0.04 | 0.12 | 0.03 |
| aube | 0.15 | 0.22 | 0.07 | 0.11 | 0.12 | 0.46 | 0.13 |
| deno | 0.32 | 0.64 | 0.13 | 0.73 | 0.31 | 0.96 | 0.41 |
| yarn (zpm) | 0.43 | 0.44 | 0.22 | 1.61 | 0.41 | 2.47 | 0.46 |
| vlt | 1.12 | 0.66 | 0.51 | 0.98 | 1.08 | 3.75 | 0.84 |
| pnpm | 0.36 | 1.61 | 0.18 | 0.40 | 0.58 | 0.92 | 0.25 |
| upm | 1.11 | 1.23 | 0.63 | 1.22 | 0.87 | 2.58 | 0.74 |
| npm | 1.57 | 0.91 | 0.58 | 1.27 | 1.26 | 5.13 | 1.05 |
| yarn (berry) | 2.42 | 1.68 | 1.09 | 2.80 | 1.85 | 9.03 | 2.00 |
| yarn | 2.95 | 3.80 | 1.60 | 3.11 | 2.52 | 6.56 | 2.17 |

## Install footprint

### Package count

Packages each tool installed, counted from the installed tree after the run.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 277 | 1688 | 1595 | 363 | 465 | 58 | 448 |
| bnpm | 277 | 1638 | 1341 | 355 | 437 | 58 | 435 |
| bnpm (global store) | 277 | 1638 | 1341 | 355 | 437 | 58 | 435 |
| aube | 277 | 1622 | 1342 | 355 | 448 | 58 | 431 |
| deno | 280 | 1559 | 1338 | 359 | 445 | 59 | 432 |
| yarn (zpm) | 276 | 2817 | 1552 | 363 | 484 | 60 | 453 |
| vlt | 277 | 1599 | 1345 | 355 | 438 | 58 | 432 |
| pnpm | 277 | 1787 | 1341 | 355 | 447 | 58 | 433 |
| upm | 277 | 1639 | 1352 | 355 | 438 | 58 | 435 |
| npm | 277 | 1876 | 1461 | 363 | 451 | 58 | 456 |
| yarn (berry) | 276 | 1897 | 1373 | 362 | 448 | 58 | 445 |
| yarn | 279 | 1835 | 1390 | 365 | 451 | 59 | 449 |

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

