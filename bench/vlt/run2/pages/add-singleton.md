---
title: "Package managers — vltpkg/benchmarks with bnpm 0.3.3"
scenario: "add-singleton"
---

1. [vltpkg/benchmarks with bnpm 0.3.3](README.md)
2. Package managers
3. add-singleton

add-singleton

# `bun` is fastest at 60ms, 13.0× faster than `npm`.

Add one never-before-fetched package with zero dependencies (@vltpkg/xdg) to an installed project: lockfile, node_modules and the project's cache all present.

Mean install time across 7 fixtures, from the run of 2026-12-29 (run 2) on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

- Run: 2026-12-29 (run 2), one run (no trend window).
- Measured: mean install time across 7 fixtures, on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 60ms

bun

**Against npm**: 13.0×

faster, on the mean

**Fixtures won**: 7 / 7

where bun was fastest outright

**Spread**: 35.8×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added twice: its default layout (bnpm) and its opt-in global store (bnpm (global store), the same binary with --global-store); every result file is in bench/vlt/run2/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bun | bun | 0.06 | 29.1% | 13.0× faster | 7/7 | 1.5.0 |
| 2 | bnpm | bnpm | 0.182 | 15.6% | 4.3× faster | 7/7 | 0.3.3 (Blood 0.0.26) |
| 3 | bnpm (global store) | bnpmgvs | 0.184 | 41.6% | 4.2× faster | 7/7 | 0.3.3, --global-store |
| 4 | deno | deno | 0.304 | 10.0% | 2.5× faster | 7/7 | 2.9.10 |
| 5 | aube | aube | 0.31 | 16.1% | 2.5× faster | 7/7 | 2.14.0 |
| 6 | yarn (zpm) | zpm | 0.605 | 8.8% | 1.28× faster | 7/7 | 6.0.0-rc.20 |
| 7 | vlt | vlt | 0.635 | 7.7% | 1.22× faster | 7/7 | 1.10.1 |
| 8 | pnpm | pnpm | 0.68 | 15.1% | 1.14× faster | 7/7 | 12.31.0 |
| 9 | upm | upm | 0.735 | 2.6% | 1.05× faster | 7/7 | 1.5.1 |
| 10 | npm | npm | 0.773 | 1.8% | baseline | 7/7 | 12.2.3 |
| 11 | yarn (berry) | berry | 1.391 | 5.7% | 1.80× slower | 7/7 | 4.19.0 |
| 12 | yarn | yarn | 2.132 | 1.7% | 2.8× slower | 7/7 | 1.22.22 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 60ms | 13.0× faster |
| bnpm | 182ms | 4.3× faster |
| bnpm (global store) | 184ms | 4.2× faster |
| deno | 304ms | 2.5× faster |
| aube | 310ms | 2.5× faster |
| yarn (zpm) | 605ms | 1.28× faster |
| vlt | 635ms | 1.22× faster |
| pnpm | 680ms | 1.14× faster |
| upm | 735ms | 1.05× faster |
| npm | 773ms | baseline |
| yarn (berry) | 1.39s | 1.80× slower |
| yarn | 2.13s | 2.8× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 48ms | 10.3× faster |
| bnpm (global store) | 153ms | 3.2× faster |
| bnpm | 160ms | 3.1× faster |
| pnpm | 175ms | 2.8× faster |
| deno | 184ms | 2.7× faster |
| aube | 235ms | 2.1× faster |
| yarn (zpm) | 320ms | 1.54× faster |
| upm | 421ms | 1.17× faster |
| npm | 492ms | baseline |
| vlt | 514ms | 1.04× slower |
| yarn (berry) | 774ms | 1.57× slower |
| yarn | 896ms | 1.82× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 85ms | 20.4× faster |
| bnpm | 214ms | 8.1× faster |
| bnpm (global store) | 224ms | 7.7× faster |
| deno | 666ms | 2.6× faster |
| aube | 706ms | 2.5× faster |
| vlt | 1.15s | 1.51× faster |
| yarn (zpm) | 1.5s | 1.16× faster |
| npm | 1.74s | baseline |
| upm | 2.11s | 1.21× slower |
| pnpm | 3.09s | 1.78× slower |
| yarn (berry) | 3.31s | 1.91× slower |
| yarn | 7.7s | 4.4× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 67ms | 15.9× faster |
| bnpm (global store) | 175ms | 6.0× faster |
| bnpm | 222ms | 4.8× faster |
| deno | 264ms | 4.0× faster |
| aube | 287ms | 3.7× faster |
| pnpm | 491ms | 2.2× faster |
| yarn (zpm) | 543ms | 1.95× faster |
| vlt | 831ms | 1.27× faster |
| upm | 942ms | 1.12× faster |
| npm | 1.06s | baseline |
| yarn (berry) | 1.75s | 1.65× slower |
| yarn | 2.36s | 2.2× slower |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 48ms | 11.8× faster |
| bnpm (global store) | 161ms | 3.6× faster |
| bnpm | 180ms | 3.2× faster |
| aube | 267ms | 2.1× faster |
| deno | 330ms | 1.73× faster |
| pnpm | 337ms | 1.70× faster |
| vlt | 484ms | 1.18× faster |
| upm | 534ms | 1.07× faster |
| npm | 572ms | baseline |
| yarn (zpm) | 739ms | 1.29× slower |
| yarn (berry) | 1.16s | 2.0× slower |
| yarn | 1.23s | 2.2× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 50ms | 12.7× faster |
| bnpm (global store) | 168ms | 3.8× faster |
| bnpm | 169ms | 3.8× faster |
| aube | 238ms | 2.7× faster |
| deno | 244ms | 2.6× faster |
| pnpm | 303ms | 2.1× faster |
| yarn (zpm) | 429ms | 1.49× faster |
| upm | 490ms | 1.30× faster |
| vlt | 615ms | 1.04× faster |
| npm | 637ms | baseline |
| yarn (berry) | 1.01s | 1.58× slower |
| yarn | 1.21s | 1.90× slower |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 44ms | 9.2× faster |
| pnpm | 120ms | 3.4× faster |
| deno | 153ms | 2.7× faster |
| bnpm | 170ms | 2.4× faster |
| aube | 223ms | 1.82× faster |
| upm | 239ms | 1.70× faster |
| bnpm (global store) | 242ms | 1.68× faster |
| yarn (zpm) | 283ms | 1.44× faster |
| vlt | 397ms | 1.02× faster |
| npm | 406ms | baseline |
| yarn | 490ms | 1.21× slower |
| yarn (berry) | 699ms | 1.72× slower |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 75ms | 6.8× faster |
| bnpm | 159ms | 3.2× faster |
| bnpm (global store) | 164ms | 3.1× faster |
| aube | 216ms | 2.4× faster |
| pnpm | 237ms | 2.2× faster |
| deno | 287ms | 1.78× faster |
| upm | 407ms | 1.26× faster |
| yarn (zpm) | 416ms | 1.23× faster |
| vlt | 453ms | 1.13× faster |
| npm | 511ms | baseline |
| yarn (berry) | 1.04s | 2.0× slower |
| yarn | 1.04s | 2.0× slower |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 0.048 | 0.085 | 0.067 | 0.048 | 0.05 | 0.044 | 0.075 |
| bnpm | 0.16 | 0.214 | 0.222 | 0.18 | 0.169 | 0.17 | 0.159 |
| bnpm (global store) | 0.153 | 0.224 | 0.175 | 0.161 | 0.168 | 0.242 | 0.164 |
| deno | 0.184 | 0.666 | 0.264 | 0.33 | 0.244 | 0.153 | 0.287 |
| aube | 0.235 | 0.706 | 0.287 | 0.267 | 0.238 | 0.223 | 0.216 |
| yarn (zpm) | 0.32 | 1.504 | 0.543 | 0.739 | 0.429 | 0.283 | 0.416 |
| vlt | 0.514 | 1.148 | 0.831 | 0.484 | 0.615 | 0.397 | 0.453 |
| pnpm | 0.175 | 3.094 | 0.491 | 0.337 | 0.303 | 0.12 | 0.237 |
| upm | 0.421 | 2.108 | 0.942 | 0.534 | 0.49 | 0.239 | 0.407 |
| npm | 0.492 | 1.738 | 1.056 | 0.572 | 0.637 | 0.406 | 0.511 |
| yarn (berry) | 0.774 | 3.312 | 1.747 | 1.158 | 1.01 | 0.699 | 1.037 |
| yarn | 0.896 | 7.701 | 2.362 | 1.232 | 1.208 | 0.49 | 1.037 |

## Per-package install time

Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.

### Per-package time by tool

Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.

| Tool | Per package | Against npm |
| --- | --- | --- |
| bun | 0.2ms | 10.1× faster |
| bnpm | 0.7ms | 2.9× faster |
| deno | 0.8ms | 2.4× faster |
| bnpm (global store) | 0.9ms | 2.3× faster |
| pnpm | 1.0ms | 2.1× faster |
| aube | 1.0ms | 2.0× faster |
| yarn (zpm) | 1.5ms | 1.37× faster |
| upm | 1.6ms | 1.30× faster |
| vlt | 2.0ms | 1.05× faster |
| npm | 2.1ms | baseline |
| yarn (berry) | 3.6ms | 1.77× slower |
| yarn | 3.7ms | 1.78× slower |

### Per-package time data

Milliseconds per installed package, per fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 0.17 | 0.05 | 0.04 | 0.13 | 0.11 | 0.75 | 0.17 |
| bnpm | 0.58 | 0.13 | 0.17 | 0.51 | 0.39 | 2.88 | 0.36 |
| bnpm (global store) | 0.55 | 0.14 | 0.13 | 0.45 | 0.38 | 4.10 | 0.38 |
| deno | 0.65 | 0.43 | 0.20 | 0.92 | 0.54 | 2.55 | 0.66 |
| aube | 0.84 | 0.43 | 0.21 | 0.75 | 0.53 | 3.78 | 0.50 |
| yarn (zpm) | 1.16 | 0.53 | 0.35 | 2.03 | 0.88 | 4.63 | 0.92 |
| vlt | 1.85 | 0.72 | 0.62 | 1.36 | 1.40 | 6.73 | 1.05 |
| pnpm | 0.63 | 1.73 | 0.37 | 0.95 | 0.68 | 2.03 | 0.55 |
| upm | 1.52 | 1.29 | 0.70 | 1.50 | 1.12 | 4.05 | 0.93 |
| npm | 1.77 | 0.93 | 0.72 | 1.57 | 1.41 | 6.88 | 1.12 |
| yarn (berry) | 2.79 | 1.75 | 1.27 | 3.19 | 2.25 | 11.85 | 2.32 |
| yarn | 3.20 | 4.19 | 1.70 | 3.37 | 2.67 | 8.16 | 2.30 |

## Install footprint

### Package count

Packages each tool installed, counted from the installed tree after the run.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 278 | 1689 | 1596 | 364 | 466 | 59 | 449 |
| bnpm | 278 | 1639 | 1342 | 356 | 438 | 59 | 436 |
| bnpm (global store) | 278 | 1639 | 1342 | 356 | 438 | 59 | 436 |
| deno | 281 | 1560 | 1339 | 360 | 449 | 60 | 433 |
| aube | 278 | 1623 | 1343 | 356 | 449 | 59 | 432 |
| yarn (zpm) | 277 | 2818 | 1553 | 364 | 485 | 61 | 454 |
| vlt | 278 | 1600 | 1346 | 356 | 439 | 59 | 433 |
| pnpm | 278 | 1788 | 1342 | 356 | 448 | 59 | 434 |
| upm | 278 | 1640 | 1353 | 356 | 439 | 59 | 436 |
| npm | 278 | 1877 | 1462 | 364 | 452 | 59 | 457 |
| yarn (berry) | 277 | 1898 | 1374 | 363 | 449 | 59 | 446 |
| yarn | 280 | 1836 | 1391 | 366 | 452 | 60 | 450 |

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

