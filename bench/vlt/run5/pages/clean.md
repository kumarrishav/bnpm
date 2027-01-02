---
title: "Package managers — vltpkg/benchmarks with bnpm 0.4.4"
scenario: "clean"
---

1. [vltpkg/benchmarks with bnpm 0.4.4](README.md)
2. Package managers
3. clean

clean

# `bun` is fastest at 2.48s, 11.7× faster than `npm`.

A first install on a fresh machine. Every package is resolved, downloaded and linked from scratch.

Mean install time across 7 fixtures, from the run of 2027-01-02 (run 5) on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

- Run: 2027-01-02 (run 5), one run (no trend window).
- Measured: mean install time across 7 fixtures, on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 2.48s

bun

**Against npm**: 11.7×

faster, on the mean

**Fixtures won**: 3 / 7

where bun was fastest outright

**Spread**: 13.4×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added twice: its default layout (bnpm) and its opt-in global store (bnpm (global store), the same binary with --global-store); every result file is in bench/vlt/run5/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bun | bun | 2.477 | 14.9% | 11.7× faster | 7/7 | 1.5.0 |
| 2 | bnpm (global store) | bnpmgvs | 2.503 | 3.9% | 11.5× faster | 7/7 | 0.4.4, --global-store |
| 3 | bnpm | bnpm | 2.66 | 7.0% | 10.9× faster | 7/7 | 0.4.4 (Blood 0.0.30) |
| 4 | deno | deno | 3.671 | 6.6% | 7.9× faster | 7/7 | 2.9.10 |
| 5 | aube | aube | 4.162 | 4.3% | 6.9× faster | 7/7 | 2.14.0 |
| 6 | pnpm | pnpm | 4.634 | 6.5% | 6.2× faster | 7/7 | 12.31.0 |
| 7 | upm | upm | 6.157 | 3.0% | 4.7× faster | 7/7 | 1.5.1 |
| 8 | vlt | vlt | 7.626 | 4.7% | 3.8× faster | 7/7 | 1.10.1 |
| 9 | yarn (zpm) | zpm | 7.858 | 2.4% | 3.7× faster | 7/7 | 6.0.0-rc.20 |
| 10 | yarn (berry) | berry | 18.06 | 1.8% | 1.60× faster | 7/7 | 4.19.0 |
| 11 | npm | npm | 28.905 | 3.7% | baseline | 7/7 | 12.2.3 |
| 12 | yarn | yarn | 33.113 | 3.9% | 1.15× slower | 7/7 | 1.22.22 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 2.48s | 11.7× faster |
| bnpm (global store) | 2.5s | 11.5× faster |
| bnpm | 2.66s | 10.9× faster |
| deno | 3.67s | 7.9× faster |
| aube | 4.16s | 6.9× faster |
| pnpm | 4.63s | 6.2× faster |
| upm | 6.16s | 4.7× faster |
| vlt | 7.63s | 3.8× faster |
| yarn (zpm) | 7.86s | 3.7× faster |
| yarn (berry) | 18.1s | 1.60× faster |
| npm | 28.9s | baseline |
| yarn | 33.1s | 1.15× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 694ms | 19.6× faster |
| bnpm | 730ms | 18.6× faster |
| bun | 744ms | 18.3× faster |
| deno | 1.28s | 10.6× faster |
| pnpm | 1.5s | 9.1× faster |
| aube | 1.61s | 8.4× faster |
| yarn (zpm) | 1.68s | 8.1× faster |
| upm | 2.6s | 5.2× faster |
| vlt | 3.8s | 3.6× faster |
| yarn (berry) | 5.46s | 2.5× faster |
| yarn | 13.4s | 1.01× faster |
| npm | 13.6s | baseline |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 11.2s | 7.1× faster |
| bnpm (global store) | 11.5s | 6.9× faster |
| deno | 12s | 6.6× faster |
| bnpm | 12.3s | 6.5× faster |
| aube | 16.1s | 5.0× faster |
| pnpm | 17.6s | 4.5× faster |
| upm | 19.7s | 4.0× faster |
| vlt | 22.7s | 3.5× faster |
| yarn (zpm) | 34.3s | 2.3× faster |
| yarn (berry) | 69s | 1.15× faster |
| npm | 79.7s | baseline |
| yarn | 117s | 1.47× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 1.75s | 22.2× faster |
| bnpm (global store) | 1.77s | 22.0× faster |
| bnpm | 1.93s | 20.2× faster |
| deno | 3.21s | 12.1× faster |
| aube | 3.43s | 11.3× faster |
| pnpm | 3.95s | 9.8× faster |
| yarn (zpm) | 4.57s | 8.5× faster |
| upm | 7.28s | 5.3× faster |
| vlt | 8.66s | 4.5× faster |
| yarn (berry) | 14.8s | 2.6× faster |
| yarn | 31.3s | 1.24× faster |
| npm | 38.8s | baseline |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 1.26s | 16.2× faster |
| bnpm | 1.3s | 15.8× faster |
| bun | 1.38s | 14.8× faster |
| aube | 2.65s | 7.7× faster |
| pnpm | 3.68s | 5.6× faster |
| deno | 3.73s | 5.5× faster |
| upm | 4.66s | 4.4× faster |
| vlt | 5.26s | 3.9× faster |
| yarn (zpm) | 5.7s | 3.6× faster |
| yarn (berry) | 14.6s | 1.41× faster |
| npm | 20.5s | baseline |
| yarn | 28.2s | 1.38× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 871ms | 25.0× faster |
| bnpm (global store) | 1.01s | 21.7× faster |
| bnpm | 1.02s | 21.3× faster |
| deno | 1.97s | 11.0× faster |
| aube | 2.06s | 10.6× faster |
| pnpm | 2.11s | 10.3× faster |
| yarn (zpm) | 2.78s | 7.8× faster |
| upm | 3.81s | 5.7× faster |
| vlt | 5.33s | 4.1× faster |
| yarn (berry) | 8.38s | 2.6× faster |
| yarn | 21s | 1.04× faster |
| npm | 21.8s | baseline |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 293ms | 16.1× faster |
| bnpm | 294ms | 16.0× faster |
| bun | 300ms | 15.7× faster |
| pnpm | 582ms | 8.1× faster |
| deno | 688ms | 6.8× faster |
| aube | 984ms | 4.8× faster |
| upm | 1.08s | 4.3× faster |
| yarn (zpm) | 1.29s | 3.7× faster |
| vlt | 1.94s | 2.4× faster |
| yarn (berry) | 3.3s | 1.43× faster |
| yarn | 4.67s | 1.01× faster |
| npm | 4.7s | baseline |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 970ms | 24.0× faster |
| bnpm | 1.06s | 22.0× faster |
| bun | 1.1s | 21.2× faster |
| aube | 2.34s | 9.9× faster |
| deno | 2.77s | 8.4× faster |
| pnpm | 2.97s | 7.8× faster |
| upm | 3.98s | 5.8× faster |
| yarn (zpm) | 4.7s | 5.0× faster |
| vlt | 5.68s | 4.1× faster |
| yarn (berry) | 10.9s | 2.1× faster |
| yarn | 16.4s | 1.42× faster |
| npm | 23.3s | baseline |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 0.744 | 11.191 | 1.751 | 1.382 | 0.871 | 0.3 | 1.099 |
| bnpm (global store) | 0.694 | 11.531 | 1.767 | 1.263 | 1.006 | 0.293 | 0.97 |
| bnpm | 0.73 | 12.291 | 1.925 | 1.298 | 1.025 | 0.294 | 1.057 |
| deno | 1.281 | 12.05 | 3.207 | 3.727 | 1.975 | 0.688 | 2.77 |
| aube | 1.613 | 16.055 | 3.433 | 2.649 | 2.063 | 0.984 | 2.341 |
| pnpm | 1.499 | 17.644 | 3.953 | 3.682 | 2.106 | 0.582 | 2.974 |
| upm | 2.601 | 19.684 | 7.282 | 4.662 | 3.807 | 1.082 | 3.984 |
| vlt | 3.799 | 22.702 | 8.659 | 5.262 | 5.334 | 1.943 | 5.68 |
| yarn (zpm) | 1.682 | 34.277 | 4.573 | 5.703 | 2.781 | 1.287 | 4.701 |
| yarn (berry) | 5.463 | 69.047 | 14.758 | 14.559 | 8.379 | 3.301 | 10.914 |
| npm | 13.584 | 79.693 | 38.814 | 20.476 | 21.792 | 4.704 | 23.274 |
| yarn | 13.434 | 116.797 | 31.32 | 28.171 | 20.979 | 4.673 | 16.421 |

## Per-package install time

Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.

### Per-package time by tool

Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.

| Tool | Per package | Against npm |
| --- | --- | --- |
| bnpm (global store) | 3.4ms | 15.0× faster |
| bun | 3.4ms | 15.0× faster |
| bnpm | 3.6ms | 14.4× faster |
| deno | 6.9ms | 7.5× faster |
| pnpm | 7.2ms | 7.1× faster |
| aube | 7.6ms | 6.7× faster |
| yarn (zpm) | 10.7ms | 4.8× faster |
| upm | 11.0ms | 4.6× faster |
| vlt | 15.5ms | 3.3× faster |
| yarn (berry) | 29.9ms | 1.71× faster |
| npm | 51.2ms | baseline |
| yarn | 53.8ms | 1.05× slower |

### Per-package time data

Milliseconds per installed package, per fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 2.69 | 6.63 | 1.10 | 3.81 | 1.87 | 5.36 | 2.46 |
| bnpm (global store) | 2.50 | 6.69 | 1.32 | 3.56 | 2.30 | 5.23 | 2.24 |
| bnpm | 2.64 | 7.13 | 1.44 | 3.66 | 2.34 | 5.26 | 2.44 |
| deno | 4.58 | 7.73 | 2.40 | 10.38 | 4.40 | 12.08 | 6.44 |
| aube | 5.82 | 9.85 | 2.56 | 7.46 | 4.61 | 17.58 | 5.46 |
| pnpm | 5.41 | 9.87 | 2.95 | 10.37 | 4.72 | 10.39 | 6.90 |
| upm | 9.39 | 12.00 | 5.39 | 13.13 | 8.71 | 19.31 | 9.20 |
| vlt | 13.72 | 14.20 | 6.44 | 14.82 | 12.12 | 34.08 | 13.21 |
| yarn (zpm) | 6.10 | 12.15 | 2.95 | 15.71 | 5.76 | 22.19 | 10.40 |
| yarn (berry) | 19.79 | 36.36 | 10.75 | 40.22 | 18.74 | 58.94 | 24.47 |
| npm | 49.04 | 42.46 | 26.57 | 56.41 | 48.32 | 84.00 | 51.38 |
| yarn | 48.15 | 63.58 | 22.53 | 77.18 | 46.52 | 81.99 | 36.49 |

## Install footprint

### Package count

Packages each tool installed, counted from the installed tree after the run.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 277 | 1688 | 1595 | 363 | 465 | 56 | 447 |
| bnpm (global store) | 277 | 1723 | 1341 | 355 | 437 | 56 | 433 |
| bnpm | 277 | 1723 | 1341 | 355 | 437 | 56 | 433 |
| deno | 280 | 1559 | 1338 | 359 | 449 | 57 | 430 |
| aube | 277 | 1630 | 1342 | 355 | 447 | 56 | 429 |
| pnpm | 277 | 1788 | 1341 | 355 | 446 | 56 | 431 |
| upm | 277 | 1640 | 1352 | 355 | 437 | 56 | 433 |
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

