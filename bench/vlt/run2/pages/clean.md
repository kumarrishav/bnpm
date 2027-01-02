---
title: "Package managers — vltpkg/benchmarks with bnpm 0.3.3"
scenario: "clean"
---

1. [vltpkg/benchmarks with bnpm 0.3.3](README.md)
2. Package managers
3. clean

clean

# `bnpm (global store)` is fastest at 2.19s, 11.5× faster than `npm`.

A first install on a fresh machine. Every package is resolved, downloaded and linked from scratch.

Mean install time across 7 fixtures, from the run of 2026-12-29 (run 2) on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

- Run: 2026-12-29 (run 2), one run (no trend window).
- Measured: mean install time across 7 fixtures, on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 2.19s

bnpm (global store)

**Against npm**: 11.5×

faster, on the mean

**Fixtures won**: 2 / 7

where bnpm (global store) was fastest outright

**Spread**: 14.3×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added twice: its default layout (bnpm) and its opt-in global store (bnpm (global store), the same binary with --global-store); every result file is in bench/vlt/run2/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bnpm (global store) | bnpmgvs | 2.186 | 16.2% | 11.5× faster | 7/7 | 0.3.3, --global-store |
| 2 | bnpm | bnpm | 2.227 | 5.8% | 11.2× faster | 7/7 | 0.3.3 (Blood 0.0.26) |
| 3 | bun | bun | 2.345 | 20.3% | 10.7× faster | 7/7 | 1.5.0 |
| 4 | deno | deno | 3.866 | 4.8% | 6.5× faster | 7/7 | 2.9.10 |
| 5 | aube | aube | 4.134 | 10.0% | 6.1× faster | 7/7 | 2.14.0 |
| 6 | pnpm | pnpm | 4.625 | 5.3% | 5.4× faster | 7/7 | 12.31.0 |
| 7 | upm | upm | 6.055 | 4.4% | 4.1× faster | 7/7 | 1.5.1 |
| 8 | vlt | vlt | 7.232 | 2.1% | 3.5× faster | 7/7 | 1.10.1 |
| 9 | yarn (zpm) | zpm | 7.466 | 1.7% | 3.4× faster | 7/7 | 6.0.0-rc.20 |
| 10 | yarn (berry) | berry | 17.062 | 2.5% | 1.47× faster | 7/7 | 4.19.0 |
| 11 | npm | npm | 25.035 | 2.6% | baseline | 7/7 | 12.2.3 |
| 12 | yarn | yarn | 31.289 | 1.5% | 1.25× slower | 7/7 | 1.22.22 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 2.19s | 11.5× faster |
| bnpm | 2.23s | 11.2× faster |
| bun | 2.34s | 10.7× faster |
| deno | 3.87s | 6.5× faster |
| aube | 4.13s | 6.1× faster |
| pnpm | 4.63s | 5.4× faster |
| upm | 6.06s | 4.1× faster |
| vlt | 7.23s | 3.5× faster |
| yarn (zpm) | 7.47s | 3.4× faster |
| yarn (berry) | 17.1s | 1.47× faster |
| npm | 25s | baseline |
| yarn | 31.3s | 1.25× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 724ms | 15.4× faster |
| bnpm (global store) | 777ms | 14.3× faster |
| bnpm | 816ms | 13.7× faster |
| aube | 1.6s | 7.0× faster |
| yarn (zpm) | 1.65s | 6.7× faster |
| pnpm | 1.73s | 6.4× faster |
| deno | 2.08s | 5.3× faster |
| upm | 3.16s | 3.5× faster |
| vlt | 3.59s | 3.1× faster |
| yarn (berry) | 5.4s | 2.1× faster |
| npm | 11.1s | baseline |
| yarn | 13.9s | 1.24× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm | 9.04s | 8.5× faster |
| bnpm (global store) | 9.22s | 8.3× faster |
| bun | 10.7s | 7.2× faster |
| deno | 11.7s | 6.5× faster |
| aube | 16.9s | 4.6× faster |
| pnpm | 17.3s | 4.5× faster |
| upm | 19.2s | 4.0× faster |
| vlt | 22.1s | 3.5× faster |
| yarn (zpm) | 32.7s | 2.4× faster |
| yarn (berry) | 65.2s | 1.18× faster |
| npm | 76.8s | baseline |
| yarn | 110s | 1.43× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 1.46s | 21.2× faster |
| bnpm (global store) | 1.73s | 17.9× faster |
| bnpm | 1.94s | 16.0× faster |
| aube | 2.91s | 10.6× faster |
| deno | 2.92s | 10.6× faster |
| pnpm | 3.93s | 7.9× faster |
| yarn (zpm) | 4.36s | 7.1× faster |
| upm | 6.72s | 4.6× faster |
| vlt | 7.81s | 4.0× faster |
| yarn (berry) | 14.2s | 2.2× faster |
| yarn | 29.1s | 1.06× faster |
| npm | 31s | baseline |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 1.32s | 13.2× faster |
| bnpm | 1.37s | 12.7× faster |
| bun | 1.43s | 12.2× faster |
| aube | 2.71s | 6.4× faster |
| deno | 3.71s | 4.7× faster |
| pnpm | 3.74s | 4.7× faster |
| upm | 4.76s | 3.7× faster |
| vlt | 5.42s | 3.2× faster |
| yarn (zpm) | 5.84s | 3.0× faster |
| yarn (berry) | 15.1s | 1.16× faster |
| npm | 17.4s | baseline |
| yarn | 28.3s | 1.62× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 772ms | 21.4× faster |
| bnpm (global store) | 949ms | 17.4× faster |
| bnpm | 978ms | 16.9× faster |
| aube | 1.83s | 9.0× faster |
| pnpm | 2.04s | 8.1× faster |
| deno | 2.29s | 7.2× faster |
| yarn (zpm) | 2.47s | 6.7× faster |
| upm | 3.39s | 4.9× faster |
| vlt | 4.52s | 3.6× faster |
| yarn (berry) | 7.22s | 2.3× faster |
| npm | 16.5s | baseline |
| yarn | 19.3s | 1.17× slower |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 334ms | 14.5× faster |
| bnpm (global store) | 364ms | 13.3× faster |
| bnpm | 477ms | 10.1× faster |
| aube | 975ms | 4.9× faster |
| pnpm | 1.1s | 4.4× faster |
| yarn (zpm) | 1.25s | 3.9× faster |
| deno | 1.35s | 3.6× faster |
| upm | 1.61s | 3.0× faster |
| vlt | 2.14s | 2.3× faster |
| yarn (berry) | 3.43s | 1.40× faster |
| yarn | 4.62s | 1.04× faster |
| npm | 4.82s | baseline |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 942ms | 18.7× faster |
| bun | 954ms | 18.4× faster |
| bnpm | 977ms | 18.0× faster |
| aube | 2.06s | 8.5× faster |
| pnpm | 2.58s | 6.8× faster |
| deno | 2.98s | 5.9× faster |
| upm | 3.57s | 4.9× faster |
| yarn (zpm) | 4.01s | 4.4× faster |
| vlt | 5.04s | 3.5× faster |
| yarn (berry) | 8.97s | 1.96× faster |
| yarn | 14.2s | 1.24× faster |
| npm | 17.6s | baseline |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 0.777 | 9.219 | 1.733 | 1.317 | 0.949 | 0.364 | 0.942 |
| bnpm | 0.816 | 9.037 | 1.935 | 1.37 | 0.978 | 0.477 | 0.977 |
| bun | 0.724 | 10.735 | 1.463 | 1.433 | 0.772 | 0.334 | 0.954 |
| deno | 2.084 | 11.735 | 2.923 | 3.707 | 2.289 | 1.345 | 2.977 |
| aube | 1.595 | 16.854 | 2.914 | 2.706 | 1.831 | 0.975 | 2.06 |
| pnpm | 1.729 | 17.252 | 3.927 | 3.743 | 2.037 | 1.104 | 2.583 |
| upm | 3.156 | 19.178 | 6.724 | 4.764 | 3.388 | 1.607 | 3.572 |
| vlt | 3.594 | 22.092 | 7.812 | 5.423 | 4.523 | 2.135 | 5.042 |
| yarn (zpm) | 1.653 | 32.683 | 4.355 | 5.836 | 2.47 | 1.252 | 4.011 |
| yarn (berry) | 5.395 | 65.187 | 14.159 | 15.072 | 7.216 | 3.433 | 8.973 |
| npm | 11.144 | 76.812 | 30.964 | 17.437 | 16.491 | 4.821 | 17.576 |
| yarn | 13.874 | 109.606 | 29.13 | 28.328 | 19.299 | 4.618 | 14.171 |

## Per-package install time

Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.

### Per-package time by tool

Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.

| Tool | Per package | Against npm |
| --- | --- | --- |
| bun | 3.3ms | 13.2× faster |
| bnpm (global store) | 3.4ms | 12.8× faster |
| bnpm | 3.8ms | 11.7× faster |
| aube | 7.4ms | 6.0× faster |
| pnpm | 8.4ms | 5.2× faster |
| deno | 8.9ms | 5.0× faster |
| yarn (zpm) | 10.2ms | 4.3× faster |
| upm | 12.2ms | 3.6× faster |
| vlt | 15.1ms | 2.9× faster |
| yarn (berry) | 28.8ms | 1.53× faster |
| npm | 44.1ms | baseline |
| yarn | 51.5ms | 1.17× slower |

### Per-package time data

Milliseconds per installed package, per fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 2.81 | 5.63 | 1.29 | 3.71 | 2.17 | 6.27 | 2.17 |
| bnpm | 2.95 | 5.52 | 1.44 | 3.86 | 2.24 | 8.23 | 2.25 |
| bun | 2.61 | 6.36 | 0.92 | 3.95 | 1.66 | 5.75 | 2.13 |
| deno | 7.44 | 7.53 | 2.18 | 10.33 | 5.09 | 22.80 | 6.89 |
| aube | 5.76 | 10.34 | 2.17 | 7.62 | 4.09 | 16.81 | 4.78 |
| pnpm | 6.24 | 9.65 | 2.93 | 10.54 | 4.56 | 19.04 | 5.96 |
| upm | 11.39 | 11.70 | 4.97 | 13.42 | 7.73 | 27.71 | 8.21 |
| vlt | 12.98 | 13.82 | 5.81 | 15.28 | 10.28 | 36.19 | 11.67 |
| yarn (zpm) | 5.99 | 11.60 | 2.81 | 16.08 | 5.10 | 20.87 | 8.86 |
| yarn (berry) | 19.55 | 34.36 | 10.31 | 41.64 | 16.11 | 59.19 | 20.16 |
| npm | 40.23 | 40.94 | 21.19 | 48.04 | 36.56 | 83.11 | 38.54 |
| yarn | 49.73 | 59.73 | 20.96 | 77.61 | 42.79 | 78.27 | 31.56 |

## Install footprint

### Package count

Packages each tool installed, counted from the installed tree after the run.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 277 | 1638 | 1341 | 355 | 437 | 58 | 435 |
| bnpm | 277 | 1638 | 1341 | 355 | 437 | 58 | 435 |
| bun | 277 | 1688 | 1595 | 363 | 465 | 58 | 448 |
| deno | 280 | 1559 | 1338 | 359 | 450 | 59 | 432 |
| aube | 277 | 1630 | 1342 | 355 | 448 | 58 | 431 |
| pnpm | 277 | 1787 | 1341 | 355 | 447 | 58 | 433 |
| upm | 277 | 1639 | 1352 | 355 | 438 | 58 | 435 |
| vlt | 277 | 1599 | 1345 | 355 | 440 | 59 | 432 |
| yarn (zpm) | 276 | 2817 | 1552 | 363 | 484 | 60 | 453 |
| yarn (berry) | 276 | 1897 | 1373 | 362 | 448 | 58 | 445 |
| npm | 277 | 1876 | 1461 | 363 | 451 | 58 | 456 |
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

