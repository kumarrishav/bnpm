---
title: "Package managers — vltpkg/benchmarks with bnpm 0.3.3"
scenario: "lockfile"
---

1. [vltpkg/benchmarks with bnpm 0.3.3](README.md)
2. Package managers
3. lockfile

lockfile

# `bnpm (global store)` is fastest at 1.39s, 5.4× faster than `npm`.

A lockfile pins the graph, but nothing is cached and nothing is installed. Resolution is skipped; download is not.

Mean install time across 7 fixtures, from the run of 2026-12-29 (run 2) on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

- Run: 2026-12-29 (run 2), one run (no trend window).
- Measured: mean install time across 7 fixtures, on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 1.39s

bnpm (global store)

**Against npm**: 5.4×

faster, on the mean

**Fixtures won**: 1 / 7

where bnpm (global store) was fastest outright

**Spread**: 19.2×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added twice: its default layout (bnpm) and its opt-in global store (bnpm (global store), the same binary with --global-store); every result file is in bench/vlt/run2/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bnpm (global store) | bnpmgvs | 1.388 | 4.2% | 5.4× faster | 7/7 | 0.3.3, --global-store |
| 2 | bnpm | bnpm | 1.698 | 46.8% | 4.4× faster | 7/7 | 0.3.3 (Blood 0.0.26) |
| 3 | bun | bun | 1.922 | 18.6% | 3.9× faster | 7/7 | 1.5.0 |
| 4 | aube | aube | 2.12 | 7.8% | 3.6× faster | 7/7 | 2.14.0 |
| 5 | deno | deno | 2.536 | 13.4% | 3.0× faster | 7/7 | 2.9.10 |
| 6 | vlt | vlt | 2.932 | 1.7% | 2.6× faster | 7/7 | 1.10.1 |
| 7 | pnpm | pnpm | 3.887 | 2.5% | 1.94× faster | 7/7 | 12.31.0 |
| 8 | upm | upm | 4.305 | 5.3% | 1.75× faster | 7/7 | 1.5.1 |
| 9 | yarn (zpm) | zpm | 4.499 | 0.8% | 1.68× faster | 7/7 | 6.0.0-rc.20 |
| 10 | npm | npm | 7.545 | 1.2% | baseline | 7/7 | 12.2.3 |
| 11 | yarn (berry) | berry | 10.468 | 4.1% | 1.39× slower | 7/7 | 4.19.0 |
| 12 | yarn | yarn | 26.675 | 2.7% | 3.5× slower | 7/7 | 1.22.22 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 1.39s | 5.4× faster |
| bnpm | 1.7s | 4.4× faster |
| bun | 1.92s | 3.9× faster |
| aube | 2.12s | 3.6× faster |
| deno | 2.54s | 3.0× faster |
| vlt | 2.93s | 2.6× faster |
| pnpm | 3.89s | 1.94× faster |
| upm | 4.3s | 1.75× faster |
| yarn (zpm) | 4.5s | 1.68× faster |
| npm | 7.55s | baseline |
| yarn (berry) | 10.5s | 1.39× slower |
| yarn | 26.7s | 3.5× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 403ms | 7.5× faster |
| bnpm (global store) | 446ms | 6.8× faster |
| bnpm | 454ms | 6.7× faster |
| aube | 655ms | 4.6× faster |
| yarn (zpm) | 732ms | 4.1× faster |
| deno | 934ms | 3.2× faster |
| pnpm | 1.25s | 2.4× faster |
| vlt | 1.39s | 2.2× faster |
| upm | 1.59s | 1.90× faster |
| npm | 3.02s | baseline |
| yarn (berry) | 3.43s | 1.14× slower |
| yarn | 12.4s | 4.1× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 5.93s | 4.5× faster |
| bnpm | 6.66s | 4.0× faster |
| vlt | 8.39s | 3.2× faster |
| deno | 8.58s | 3.1× faster |
| aube | 9.17s | 2.9× faster |
| bun | 10.1s | 2.6× faster |
| upm | 15.3s | 1.73× faster |
| pnpm | 15.6s | 1.70× faster |
| yarn (zpm) | 23.7s | 1.12× faster |
| npm | 26.5s | baseline |
| yarn (berry) | 38.6s | 1.46× slower |
| yarn | 92.1s | 3.5× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 1.04s | 8.2× faster |
| bnpm (global store) | 1.14s | 7.6× faster |
| bnpm | 1.34s | 6.4× faster |
| aube | 1.75s | 4.9× faster |
| yarn (zpm) | 1.97s | 4.3× faster |
| pnpm | 2.99s | 2.9× faster |
| deno | 3.04s | 2.8× faster |
| vlt | 4.1s | 2.1× faster |
| upm | 5.43s | 1.58× faster |
| npm | 8.58s | baseline |
| yarn (berry) | 9.45s | 1.10× slower |
| yarn | 23.2s | 2.7× slower |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 835ms | 7.1× faster |
| bnpm (global store) | 911ms | 6.5× faster |
| bnpm | 1.03s | 5.8× faster |
| aube | 1.26s | 4.7× faster |
| vlt | 2.26s | 2.6× faster |
| yarn (zpm) | 2.32s | 2.6× faster |
| deno | 2.41s | 2.5× faster |
| upm | 3.12s | 1.91× faster |
| pnpm | 3.16s | 1.89× faster |
| npm | 5.96s | baseline |
| yarn (berry) | 9.93s | 1.67× slower |
| yarn | 25.2s | 4.2× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 517ms | 8.0× faster |
| bnpm (global store) | 584ms | 7.1× faster |
| aube | 1.01s | 4.1× faster |
| yarn (zpm) | 1.1s | 3.8× faster |
| deno | 1.4s | 3.0× faster |
| bnpm | 1.63s | 2.5× faster |
| pnpm | 1.7s | 2.4× faster |
| vlt | 2.01s | 2.1× faster |
| upm | 2.11s | 1.97× faster |
| npm | 4.14s | baseline |
| yarn (berry) | 4.77s | 1.15× slower |
| yarn | 18.5s | 4.5× slower |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 180ms | 6.7× faster |
| bnpm (global store) | 203ms | 5.9× faster |
| bnpm | 242ms | 5.0× faster |
| aube | 274ms | 4.4× faster |
| deno | 309ms | 3.9× faster |
| yarn (zpm) | 629ms | 1.91× faster |
| vlt | 649ms | 1.85× faster |
| pnpm | 675ms | 1.78× faster |
| upm | 696ms | 1.73× faster |
| npm | 1.2s | baseline |
| yarn (berry) | 2.41s | 2.0× slower |
| yarn | 4.15s | 3.5× slower |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 420ms | 8.2× faster |
| bnpm (global store) | 503ms | 6.9× faster |
| bnpm | 539ms | 6.4× faster |
| aube | 727ms | 4.7× faster |
| deno | 1.07s | 3.2× faster |
| yarn (zpm) | 1.09s | 3.2× faster |
| vlt | 1.72s | 2.0× faster |
| upm | 1.86s | 1.86× faster |
| pnpm | 1.86s | 1.86× faster |
| npm | 3.45s | baseline |
| yarn (berry) | 4.67s | 1.36× slower |
| yarn | 11.2s | 3.2× slower |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 0.446 | 5.932 | 1.135 | 0.911 | 0.584 | 0.203 | 0.503 |
| bnpm | 0.454 | 6.659 | 1.337 | 1.026 | 1.626 | 0.242 | 0.539 |
| bun | 0.403 | 10.057 | 1.041 | 0.835 | 0.517 | 0.18 | 0.42 |
| aube | 0.655 | 9.167 | 1.747 | 1.256 | 1.014 | 0.274 | 0.727 |
| deno | 0.934 | 8.584 | 3.04 | 2.413 | 1.399 | 0.309 | 1.073 |
| vlt | 1.394 | 8.395 | 4.095 | 2.26 | 2.013 | 0.649 | 1.715 |
| pnpm | 1.254 | 15.57 | 2.992 | 3.158 | 1.7 | 0.675 | 1.857 |
| upm | 1.586 | 15.339 | 5.432 | 3.118 | 2.107 | 0.696 | 1.856 |
| yarn (zpm) | 0.732 | 23.651 | 1.974 | 2.318 | 1.097 | 0.629 | 1.093 |
| npm | 3.019 | 26.469 | 8.578 | 5.956 | 4.142 | 1.203 | 3.449 |
| yarn (berry) | 3.429 | 38.619 | 9.448 | 9.928 | 4.772 | 2.407 | 4.674 |
| yarn | 12.416 | 92.063 | 23.198 | 25.185 | 18.507 | 4.152 | 11.206 |

## Per-package install time

Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.

### Per-package time by tool

Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.

| Tool | Per package | Against npm |
| --- | --- | --- |
| bnpm (global store) | 2.1ms | 5.8× faster |
| bun | 2.2ms | 5.5× faster |
| bnpm | 2.7ms | 4.5× faster |
| aube | 3.1ms | 3.9× faster |
| deno | 4.1ms | 3.0× faster |
| yarn (zpm) | 4.8ms | 2.5× faster |
| vlt | 5.6ms | 2.2× faster |
| pnpm | 6.3ms | 1.92× faster |
| upm | 7.0ms | 1.73× faster |
| npm | 12.1ms | baseline |
| yarn (berry) | 18.5ms | 1.53× slower |
| yarn | 45.2ms | 3.7× slower |

### Per-package time data

Milliseconds per installed package, per fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 1.61 | 3.62 | 0.85 | 2.57 | 1.34 | 3.50 | 1.16 |
| bnpm | 1.64 | 4.07 | 1.00 | 2.89 | 3.72 | 4.18 | 1.24 |
| bun | 1.45 | 5.96 | 0.65 | 2.30 | 1.11 | 3.10 | 0.94 |
| aube | 2.37 | 5.64 | 1.30 | 3.54 | 2.26 | 4.72 | 1.69 |
| deno | 3.34 | 5.51 | 2.27 | 6.72 | 3.13 | 5.23 | 2.48 |
| vlt | 5.03 | 5.25 | 3.04 | 6.37 | 4.58 | 11.01 | 3.97 |
| pnpm | 4.53 | 8.71 | 2.23 | 8.90 | 3.80 | 11.63 | 4.29 |
| upm | 5.73 | 9.36 | 4.02 | 8.78 | 4.81 | 12.00 | 4.27 |
| yarn (zpm) | 2.65 | 8.40 | 1.27 | 6.39 | 2.27 | 10.48 | 2.41 |
| npm | 10.90 | 14.11 | 5.87 | 16.41 | 9.18 | 20.75 | 7.56 |
| yarn (berry) | 12.42 | 20.36 | 6.88 | 27.43 | 10.65 | 41.51 | 10.50 |
| yarn | 44.50 | 50.17 | 16.69 | 69.00 | 41.04 | 70.37 | 24.96 |

## Install footprint

### Package count

Packages each tool installed, counted from the installed tree after the run.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 277 | 1638 | 1341 | 355 | 437 | 58 | 435 |
| bnpm | 277 | 1638 | 1341 | 355 | 437 | 58 | 435 |
| bun | 277 | 1688 | 1595 | 363 | 465 | 58 | 448 |
| aube | 277 | 1624 | 1342 | 355 | 448 | 58 | 431 |
| deno | 280 | 1559 | 1338 | 359 | 447 | 59 | 432 |
| vlt | 277 | 1599 | 1345 | 355 | 440 | 59 | 432 |
| pnpm | 277 | 1787 | 1341 | 355 | 447 | 58 | 433 |
| upm | 277 | 1639 | 1352 | 355 | 438 | 58 | 435 |
| yarn (zpm) | 276 | 2817 | 1552 | 363 | 484 | 60 | 453 |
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

