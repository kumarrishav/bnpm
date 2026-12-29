---
title: "Package managers — vltpkg/benchmarks with bnpm (fixes applied to bnpm only)"
scenario: "cache"
---

1. [vltpkg/benchmarks with bnpm (fixes applied to bnpm only)](README.md)
2. Package managers
3. cache

cache

# `bnpm` is fastest at 624ms, 18.8× faster than `npm`.

The package cache is warm. Nothing else is: no lockfile, no node_modules.

Mean install time across 7 fixtures, from the run of 2026-12-29 on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

- Run: 2026-12-29, one run (no trend window).
- Measured: mean install time across 7 fixtures, on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 624ms

bnpm

**Against npm**: 18.8×

faster, on the mean

**Fixtures won**: 5 / 7

where bnpm was fastest outright

**Spread**: 25.1×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added the way upm is; every result file is in bench/vlt/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bnpm | bnpm | 0.624 | 31.7% | 18.8× faster | 7/7 | 0.3.1 @ 54244c3 (mixed, see caveats) |
| 2 | aube | aube | 0.634 | 175.2% | 18.5× faster | 7/7 | 2.14.0 |
| 3 | bun | bun | 0.807 | 43.8% | 14.5× faster | 7/7 | 1.5.0 |
| 4 | deno | deno | 0.909 | 16.7% | 12.9× faster | 7/7 | 2.9.10 |
| 5 | upm | upm | 1.107 | 2.2% | 10.6× faster | 7/7 | 1.5.1 |
| 6 | pnpm | pnpm | 1.171 | 29.1% | 10.0× faster | 7/7 | 12.31.0 |
| 7 | vlt | vlt | 1.306 | 29.0% | 9.0× faster | 7/7 | 1.10.1 |
| 8 | yarn (zpm) | zpm | 3.498 | 20.1% | 3.3× faster | 7/7 | 6.0.0-rc.25 |
| 9 | yarn (berry) | berry | 6.494 | 1.3% | 1.80× faster | 7/7 | 4.19.0 |
| 10 | npm | npm | 11.704 | 0.9% | baseline | 7/7 | 12.2.3 |
| 11 | yarn | yarn | 15.667 | 6.3% | 1.34× slower | 7/7 | 1.22.22 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm | 624ms | 18.8× faster |
| aube | 634ms | 18.5× faster |
| bun | 807ms | 14.5× faster |
| deno | 909ms | 12.9× faster |
| upm | 1.11s | 10.6× faster |
| pnpm | 1.17s | 10.0× faster |
| vlt | 1.31s | 9.0× faster |
| yarn (zpm) | 3.5s | 3.3× faster |
| yarn (berry) | 6.49s | 1.80× faster |
| npm | 11.7s | baseline |
| yarn | 15.7s | 1.34× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm | 64ms | 59.5× faster |
| bun | 66ms | 57.4× faster |
| aube | 164ms | 23.1× faster |
| deno | 165ms | 23.0× faster |
| pnpm | 322ms | 11.7× faster |
| upm | 363ms | 10.4× faster |
| yarn (zpm) | 370ms | 10.2× faster |
| vlt | 490ms | 7.7× faster |
| yarn (berry) | 2.08s | 1.82× faster |
| npm | 3.79s | baseline |
| yarn | 4s | 1.06× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| aube | 2.7s | 16.0× faster |
| bnpm | 3.69s | 11.7× faster |
| upm | 4.56s | 9.5× faster |
| deno | 4.64s | 9.3× faster |
| bun | 4.95s | 8.7× faster |
| vlt | 5.16s | 8.4× faster |
| pnpm | 5.33s | 8.1× faster |
| yarn (zpm) | 20s | 2.2× faster |
| yarn (berry) | 25s | 1.73× faster |
| npm | 43.3s | baseline |
| yarn | 60.1s | 1.39× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 303ms | 36.7× faster |
| bnpm | 342ms | 32.5× faster |
| aube | 542ms | 20.5× faster |
| deno | 558ms | 19.9× faster |
| pnpm | 1.13s | 9.8× faster |
| upm | 1.18s | 9.5× faster |
| yarn (zpm) | 1.35s | 8.3× faster |
| vlt | 1.43s | 7.8× faster |
| yarn (berry) | 6.21s | 1.79× faster |
| npm | 11.1s | baseline |
| yarn | 21.6s | 1.94× slower |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm | 108ms | 74.0× faster |
| bun | 129ms | 62.1× faster |
| aube | 402ms | 19.9× faster |
| deno | 402ms | 19.9× faster |
| pnpm | 448ms | 17.8× faster |
| upm | 494ms | 16.2× faster |
| vlt | 582ms | 13.7× faster |
| yarn (zpm) | 1.13s | 7.1× faster |
| yarn (berry) | 4.62s | 1.73× faster |
| npm | 8s | baseline |
| yarn | 10.2s | 1.28× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm | 76ms | 75.6× faster |
| bun | 81ms | 70.9× faster |
| aube | 229ms | 25.2× faster |
| deno | 234ms | 24.7× faster |
| pnpm | 418ms | 13.8× faster |
| upm | 489ms | 11.8× faster |
| yarn (zpm) | 573ms | 10.1× faster |
| vlt | 593ms | 9.7× faster |
| yarn (berry) | 2.9s | 1.99× faster |
| yarn | 5.04s | 1.15× faster |
| npm | 5.77s | baseline |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm | 14ms | 115.2× faster |
| bun | 19ms | 85.3× faster |
| deno | 63ms | 25.9× faster |
| aube | 93ms | 17.6× faster |
| pnpm | 113ms | 14.5× faster |
| upm | 158ms | 10.4× faster |
| yarn (zpm) | 228ms | 7.2× faster |
| vlt | 278ms | 5.9× faster |
| yarn (berry) | 1.17s | 1.39× faster |
| yarn | 1.54s | 1.06× faster |
| npm | 1.64s | baseline |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm | 76ms | 109.3× faster |
| bun | 100ms | 83.5× faster |
| aube | 305ms | 27.3× faster |
| deno | 306ms | 27.2× faster |
| pnpm | 432ms | 19.3× faster |
| upm | 509ms | 16.3× faster |
| vlt | 610ms | 13.7× faster |
| yarn (zpm) | 802ms | 10.4× faster |
| yarn (berry) | 3.5s | 2.4× faster |
| yarn | 7.13s | 1.17× faster |
| npm | 8.32s | baseline |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm | 0.064 | 3.686 | 0.342 | 0.108 | 0.076 | 0.014 | 0.076 |
| aube | 0.164 | 2.7 | 0.542 | 0.402 | 0.229 | 0.093 | 0.305 |
| bun | 0.066 | 4.948 | 0.303 | 0.129 | 0.081 | 0.019 | 0.1 |
| deno | 0.165 | 4.639 | 0.558 | 0.402 | 0.234 | 0.063 | 0.306 |
| upm | 0.363 | 4.561 | 1.177 | 0.494 | 0.489 | 0.158 | 0.509 |
| pnpm | 0.322 | 5.333 | 1.13 | 0.448 | 0.418 | 0.113 | 0.432 |
| vlt | 0.49 | 5.161 | 1.426 | 0.582 | 0.593 | 0.278 | 0.61 |
| yarn (zpm) | 0.37 | 20.038 | 1.347 | 1.131 | 0.573 | 0.228 | 0.802 |
| yarn (berry) | 2.082 | 24.982 | 6.212 | 4.615 | 2.897 | 1.174 | 3.498 |
| npm | 3.785 | 43.291 | 11.123 | 7.995 | 5.77 | 1.635 | 8.324 |
| yarn | 3.997 | 60.095 | 21.61 | 10.249 | 5.038 | 1.545 | 7.133 |

## Per-package install time

Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.

### Per-package time by tool

Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.

| Tool | Per package | Against npm |
| --- | --- | --- |
| bnpm | 0.5ms | 34.4× faster |
| bun | 0.6ms | 28.3× faster |
| aube | 0.9ms | 19.0× faster |
| deno | 1.1ms | 17.0× faster |
| pnpm | 1.4ms | 12.4× faster |
| upm | 1.6ms | 11.1× faster |
| vlt | 2.2ms | 8.3× faster |
| yarn (zpm) | 2.7ms | 6.5× faster |
| yarn (berry) | 10.4ms | 1.73× faster |
| npm | 17.9ms | baseline |
| yarn | 20.6ms | 1.15× slower |

### Per-package time data

Milliseconds per installed package, per fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm | 0.23 | 2.27 | 0.26 | 0.30 | 0.17 | 0.24 | 0.18 |
| aube | 0.59 | 1.66 | 0.40 | 1.13 | 0.51 | 1.60 | 0.71 |
| bun | 0.24 | 2.93 | 0.19 | 0.35 | 0.18 | 0.33 | 0.22 |
| deno | 0.59 | 2.98 | 0.42 | 1.12 | 0.52 | 1.07 | 0.71 |
| upm | 1.31 | 2.78 | 0.87 | 1.39 | 1.12 | 2.72 | 1.17 |
| pnpm | 1.16 | 2.98 | 0.84 | 1.26 | 0.94 | 1.94 | 1.00 |
| vlt | 1.77 | 3.23 | 1.06 | 1.64 | 1.35 | 4.72 | 1.41 |
| yarn (zpm) | 1.34 | 7.11 | 0.87 | 3.12 | 1.18 | 3.81 | 1.77 |
| yarn (berry) | 7.54 | 13.17 | 4.52 | 12.75 | 6.47 | 20.23 | 7.86 |
| npm | 13.67 | 23.08 | 7.61 | 22.03 | 12.79 | 28.19 | 18.26 |
| yarn | 14.33 | 32.75 | 15.55 | 28.08 | 11.17 | 26.18 | 15.89 |

## Install footprint

### Package count

Packages each tool installed, counted from the installed tree after the run.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm | 277 | 1627 | 1341 | 355 | 437 | 58 | 435 |
| aube | 277 | 1624 | 1342 | 355 | 448 | 58 | 431 |
| bun | 277 | 1688 | 1595 | 363 | 465 | 58 | 448 |
| deno | 280 | 1559 | 1338 | 359 | 450 | 59 | 432 |
| upm | 277 | 1639 | 1352 | 355 | 438 | 58 | 435 |
| pnpm | 277 | 1787 | 1341 | 355 | 447 | 58 | 433 |
| vlt | 277 | 1599 | 1345 | 355 | 440 | 59 | 432 |
| yarn (zpm) | 276 | 2817 | 1552 | 363 | 484 | 60 | 453 |
| yarn (berry) | 276 | 1897 | 1373 | 362 | 448 | 58 | 445 |
| npm | 277 | 1876 | 1461 | 363 | 451 | 58 | 456 |
| yarn | 279 | 1835 | 1390 | 365 | 451 | 59 | 449 |

## Caveats

- This view is not a single run. Every tool except bnpm is the main run unchanged. bnpm is the main run (c44f8b4) except: all 13 Babylon.js scenarios from machine m9 and node_modules on the other six fixtures from machine m10, both at 54244c3 (workspace and hidden-lockfile fixes), on the same machine type and tool versions. m9 and m10 re-ran bun, aube, pnpm, deno and upm next to bnpm as calibration; see README.md.
- Total time is the measurement. Per-package time and relative-to-npm are derived from it.
- Hardware differs from benchmarks.vlt.io: 2-vCPU x86-64 EC2 machines here, 4-core arm64 GitHub runners there. Every tool ran on identical machines, so rankings compare; absolute times do not match the site.
- vlt ran against registry.npmjs.org like every other tool. Its published numbers use vlt's own registry, which needs vlt's token.
- In the cache scenario bnpm can reuse a resolution it cached for the same package.json within five minutes (its default behaviour, so it was left on).
- Babylon.js scenarios were split across machines m2, m3 and helpers m11-m13, all on the same image, commits and tool versions; each scenario's result comes from one machine.
- zpm is the then-current canary (6.0.0-rc.25); vlt's workflow pins 6.0.0-rc.20.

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

- Raw results: bench/vlt/results/<fixture>/<scenario>/benchmarks.json and package-count.json
- Suite: https://github.com/vltpkg/benchmarks at 23314b3c28e5b9509a59b5b3542dfb77279dd60f
- Patch adding bnpm to the suite: bench/vlt/add-bnpm.pl
- Machine setup and run scripts: bench/vlt/aws/
- Methodology: https://github.com/vltpkg/benchmarks/blob/main/docs/METHODOLOGY.md
- Site format reproduced from: https://benchmarks.vlt.io/package-managers/average.md

