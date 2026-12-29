---
title: "Package managers — vltpkg/benchmarks with bnpm (fixes applied to bnpm only)"
scenario: "remove-overlap"
---

1. [vltpkg/benchmarks with bnpm (fixes applied to bnpm only)](README.md)
2. Package managers
3. remove-overlap

remove-overlap

# `bun` is fastest at 18ms, 42.2× faster than `npm`.

Remove that overlapping package again; its shared dependencies must stay, only what it alone needed goes.

Mean install time across 7 fixtures, from the run of 2026-12-29 on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

- Run: 2026-12-29, one run (no trend window).
- Measured: mean install time across 7 fixtures, on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 18ms

bun

**Against npm**: 42.2×

faster, on the mean

**Fixtures won**: 7 / 7

where bun was fastest outright

**Spread**: 121.7×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added the way upm is; every result file is in bench/vlt/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bun | bun | 0.018 | 22.0% | 42.2× faster | 7/7 | 1.5.0 |
| 2 | bnpm | bnpm | 0.023 | 20.5% | 32.4× faster | 7/7 | 0.3.1 @ 54244c3 (mixed, see caveats) |
| 3 | aube | aube | 0.077 | 1.7% | 9.8× faster | 7/7 | 2.14.0 |
| 4 | deno | deno | 0.243 | 53.4% | 3.1× faster | 7/7 | 2.9.10 |
| 5 | yarn (zpm) | zpm | 0.334 | 6.5% | 2.3× faster | 7/7 | 6.0.0-rc.25 |
| 6 | vlt | vlt | 0.534 | 9.4% | 1.41× faster | 7/7 | 1.10.1 |
| 7 | upm | upm | 0.696 | 2.4% | 1.08× faster | 7/7 | 1.5.1 |
| 8 | pnpm | pnpm | 0.73 | 18.9% | 1.03× faster | 7/7 | 12.31.0 |
| 9 | npm | npm | 0.754 | 2.6% | baseline | 7/7 | 12.2.3 |
| 10 | yarn (berry) | berry | 1.321 | 1.2% | 1.75× slower | 7/7 | 4.19.0 |
| 11 | yarn | yarn | 2.174 | 2.1% | 2.9× slower | 7/7 | 1.22.22 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 18ms | 42.2× faster |
| bnpm | 23ms | 32.4× faster |
| aube | 77ms | 9.8× faster |
| deno | 243ms | 3.1× faster |
| yarn (zpm) | 334ms | 2.3× faster |
| vlt | 534ms | 1.41× faster |
| upm | 696ms | 1.08× faster |
| pnpm | 730ms | 1.03× faster |
| npm | 754ms | baseline |
| yarn (berry) | 1.32s | 1.75× slower |
| yarn | 2.17s | 2.9× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 8ms | 58.9× faster |
| bnpm | 11ms | 42.0× faster |
| aube | 40ms | 11.5× faster |
| yarn (zpm) | 77ms | 5.9× faster |
| deno | 77ms | 5.9× faster |
| pnpm | 141ms | 3.2× faster |
| upm | 297ms | 1.53× faster |
| vlt | 297ms | 1.53× faster |
| npm | 455ms | baseline |
| yarn (berry) | 608ms | 1.34× slower |
| yarn | 820ms | 1.80× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 59ms | 34.4× faster |
| bnpm | 72ms | 28.1× faster |
| aube | 243ms | 8.4× faster |
| deno | 858ms | 2.4× faster |
| yarn (zpm) | 1.2s | 1.70× faster |
| vlt | 1.33s | 1.53× faster |
| npm | 2.04s | baseline |
| upm | 2.5s | 1.23× slower |
| pnpm | 3.71s | 1.82× slower |
| yarn (berry) | 3.91s | 1.92× slower |
| yarn | 8.52s | 4.2× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 22ms | 44.9× faster |
| bnpm | 29ms | 34.1× faster |
| aube | 97ms | 10.3× faster |
| deno | 175ms | 5.7× faster |
| yarn (zpm) | 356ms | 2.8× faster |
| pnpm | 483ms | 2.1× faster |
| vlt | 736ms | 1.36× faster |
| upm | 853ms | 1.17× faster |
| npm | 1s | baseline |
| yarn (berry) | 1.57s | 1.57× slower |
| yarn | 2.33s | 2.3× slower |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 9ms | 51.2× faster |
| bnpm | 18ms | 25.8× faster |
| aube | 35ms | 12.8× faster |
| deno | 224ms | 2.0× faster |
| pnpm | 226ms | 1.99× faster |
| yarn (zpm) | 301ms | 1.50× faster |
| vlt | 311ms | 1.45× faster |
| upm | 394ms | 1.15× faster |
| npm | 452ms | baseline |
| yarn (berry) | 924ms | 2.0× slower |
| yarn | 1.03s | 2.3× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 12ms | 41.7× faster |
| bnpm | 14ms | 37.3× faster |
| aube | 51ms | 9.9× faster |
| deno | 126ms | 4.0× faster |
| yarn (zpm) | 140ms | 3.6× faster |
| pnpm | 256ms | 1.97× faster |
| upm | 365ms | 1.38× faster |
| vlt | 475ms | 1.06× faster |
| npm | 504ms | baseline |
| yarn (berry) | 797ms | 1.58× slower |
| yarn | 1.08s | 2.1× slower |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 5ms | 57.8× faster |
| bnpm | 6ms | 47.8× faster |
| aube | 24ms | 12.2× faster |
| deno | 48ms | 6.1× faster |
| pnpm | 71ms | 4.1× faster |
| yarn (zpm) | 85ms | 3.4× faster |
| upm | 114ms | 2.5× faster |
| vlt | 196ms | 1.48× faster |
| npm | 291ms | baseline |
| yarn | 377ms | 1.30× slower |
| yarn (berry) | 493ms | 1.70× slower |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 10ms | 54.6× faster |
| bnpm | 13ms | 40.6× faster |
| aube | 50ms | 10.9× faster |
| yarn (zpm) | 179ms | 3.0× faster |
| deno | 192ms | 2.8× faster |
| pnpm | 224ms | 2.4× faster |
| upm | 349ms | 1.54× faster |
| vlt | 388ms | 1.39× faster |
| npm | 539ms | baseline |
| yarn (berry) | 943ms | 1.75× slower |
| yarn | 1.06s | 1.97× slower |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 0.008 | 0.059 | 0.022 | 0.009 | 0.012 | 0.005 | 0.01 |
| bnpm | 0.011 | 0.072 | 0.029 | 0.018 | 0.014 | 0.006 | 0.013 |
| aube | 0.04 | 0.243 | 0.097 | 0.035 | 0.051 | 0.024 | 0.05 |
| deno | 0.077 | 0.858 | 0.175 | 0.224 | 0.126 | 0.048 | 0.192 |
| yarn (zpm) | 0.077 | 1.2 | 0.356 | 0.301 | 0.14 | 0.085 | 0.179 |
| vlt | 0.297 | 1.332 | 0.736 | 0.311 | 0.475 | 0.196 | 0.388 |
| upm | 0.297 | 2.5 | 0.853 | 0.394 | 0.365 | 0.114 | 0.349 |
| pnpm | 0.141 | 3.707 | 0.483 | 0.226 | 0.256 | 0.071 | 0.224 |
| npm | 0.455 | 2.038 | 1.002 | 0.452 | 0.504 | 0.291 | 0.539 |
| yarn (berry) | 0.608 | 3.907 | 1.571 | 0.924 | 0.797 | 0.493 | 0.943 |
| yarn | 0.82 | 8.516 | 2.333 | 1.033 | 1.077 | 0.377 | 1.061 |

## Per-package install time

Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.

### Per-package time by tool

Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.

| Tool | Per package | Against npm |
| --- | --- | --- |
| bun | 0.0ms | 50.7× faster |
| bnpm | 0.0ms | 37.3× faster |
| aube | 0.2ms | 10.8× faster |
| deno | 0.4ms | 3.8× faster |
| yarn (zpm) | 0.6ms | 3.1× faster |
| pnpm | 0.8ms | 2.0× faster |
| upm | 1.1ms | 1.51× faster |
| vlt | 1.2ms | 1.38× faster |
| npm | 1.7ms | baseline |
| yarn (berry) | 2.9ms | 1.70× slower |
| yarn | 3.3ms | 1.94× slower |

### Per-package time data

Milliseconds per installed package, per fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 0.03 | 0.04 | 0.01 | 0.02 | 0.03 | 0.09 | 0.02 |
| bnpm | 0.04 | 0.04 | 0.02 | 0.05 | 0.03 | 0.10 | 0.03 |
| aube | 0.14 | 0.15 | 0.07 | 0.10 | 0.11 | 0.41 | 0.12 |
| deno | 0.28 | 0.55 | 0.13 | 0.62 | 0.28 | 0.81 | 0.44 |
| yarn (zpm) | 0.28 | 0.43 | 0.23 | 0.83 | 0.29 | 1.41 | 0.40 |
| vlt | 1.07 | 0.83 | 0.55 | 0.88 | 1.08 | 3.38 | 0.90 |
| upm | 1.07 | 1.53 | 0.63 | 1.11 | 0.83 | 1.97 | 0.80 |
| pnpm | 0.51 | 2.07 | 0.36 | 0.64 | 0.57 | 1.23 | 0.52 |
| npm | 1.64 | 1.09 | 0.69 | 1.24 | 1.12 | 5.01 | 1.18 |
| yarn (berry) | 2.20 | 2.06 | 1.14 | 2.55 | 1.78 | 8.50 | 2.12 |
| yarn | 2.94 | 4.64 | 1.68 | 2.83 | 2.39 | 6.39 | 2.36 |

## Install footprint

### Package count

Packages each tool installed, counted from the installed tree after the run.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 277 | 1688 | 1595 | 363 | 465 | 58 | 448 |
| bnpm | 277 | 1627 | 1341 | 355 | 437 | 58 | 435 |
| aube | 277 | 1622 | 1342 | 355 | 448 | 58 | 431 |
| deno | 280 | 1559 | 1338 | 359 | 445 | 59 | 432 |
| yarn (zpm) | 276 | 2817 | 1552 | 363 | 484 | 60 | 453 |
| vlt | 277 | 1599 | 1345 | 355 | 438 | 58 | 432 |
| upm | 277 | 1639 | 1352 | 355 | 438 | 58 | 435 |
| pnpm | 277 | 1787 | 1341 | 355 | 447 | 58 | 433 |
| npm | 277 | 1876 | 1461 | 363 | 451 | 58 | 456 |
| yarn (berry) | 276 | 1897 | 1373 | 362 | 448 | 58 | 445 |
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

