---
title: "Package managers — vltpkg/benchmarks with bnpm 0.3.3"
scenario: "remove-overlap"
---

1. [vltpkg/benchmarks with bnpm 0.3.3](README.md)
2. Package managers
3. remove-overlap

remove-overlap

# `bun` is fastest at 16ms, 45.3× faster than `npm`.

Remove that overlapping package again; its shared dependencies must stay, only what it alone needed goes.

Mean install time across 7 fixtures, from the run of 2026-12-29 (run 2) on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

- Run: 2026-12-29 (run 2), one run (no trend window).
- Measured: mean install time across 7 fixtures, on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 16ms

bun

**Against npm**: 45.3×

faster, on the mean

**Fixtures won**: 7 / 7

where bun was fastest outright

**Spread**: 125.7×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added twice: its default layout (bnpm) and its opt-in global store (bnpm (global store), the same binary with --global-store); every result file is in bench/vlt/run2/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bun | bun | 0.016 | 2.3% | 45.3× faster | 7/7 | 1.5.0 |
| 2 | bnpm | bnpm | 0.021 | 2.3% | 33.5× faster | 7/7 | 0.3.3 (Blood 0.0.26) |
| 3 | bnpm (global store) | bnpmgvs | 0.029 | 54.9% | 24.2× faster | 7/7 | 0.3.3, --global-store |
| 4 | aube | aube | 0.092 | 108.4% | 7.6× faster | 7/7 | 2.14.0 |
| 5 | deno | deno | 0.203 | 10.4% | 3.5× faster | 7/7 | 2.9.10 |
| 6 | vlt | vlt | 0.503 | 11.5% | 1.40× faster | 7/7 | 1.10.1 |
| 7 | pnpm | pnpm | 0.541 | 6.7% | 1.30× faster | 7/7 | 12.31.0 |
| 8 | upm | upm | 0.62 | 2.2% | 1.14× faster | 7/7 | 1.5.1 |
| 9 | yarn (zpm) | zpm | 0.635 | 147.5% | 1.11× faster | 7/7 | 6.0.0-rc.20 |
| 10 | npm | npm | 0.705 | 2.4% | baseline | 7/7 | 12.2.3 |
| 11 | yarn (berry) | berry | 1.247 | 1.6% | 1.77× slower | 7/7 | 4.19.0 |
| 12 | yarn | yarn | 1.957 | 1.5% | 2.8× slower | 7/7 | 1.22.22 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 16ms | 45.3× faster |
| bnpm | 21ms | 33.5× faster |
| bnpm (global store) | 29ms | 24.2× faster |
| aube | 92ms | 7.6× faster |
| deno | 203ms | 3.5× faster |
| vlt | 503ms | 1.40× faster |
| pnpm | 541ms | 1.30× faster |
| upm | 620ms | 1.14× faster |
| yarn (zpm) | 635ms | 1.11× faster |
| npm | 705ms | baseline |
| yarn (berry) | 1.25s | 1.77× slower |
| yarn | 1.96s | 2.8× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 8ms | 51.9× faster |
| bnpm | 11ms | 35.1× faster |
| bnpm (global store) | 12ms | 33.6× faster |
| aube | 40ms | 10.1× faster |
| deno | 78ms | 5.1× faster |
| yarn (zpm) | 113ms | 3.5× faster |
| pnpm | 143ms | 2.8× faster |
| upm | 298ms | 1.34× faster |
| vlt | 301ms | 1.32× faster |
| npm | 399ms | baseline |
| yarn (berry) | 592ms | 1.48× slower |
| yarn | 809ms | 2.0× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 43ms | 38.8× faster |
| bnpm | 59ms | 28.8× faster |
| bnpm (global store) | 108ms | 15.6× faster |
| aube | 350ms | 4.8× faster |
| deno | 558ms | 3.0× faster |
| vlt | 1.11s | 1.53× faster |
| npm | 1.69s | baseline |
| upm | 1.99s | 1.18× slower |
| pnpm | 2.41s | 1.43× slower |
| yarn (zpm) | 2.76s | 1.64× slower |
| yarn (berry) | 3.25s | 1.93× slower |
| yarn | 6.95s | 4.1× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 21ms | 44.8× faster |
| bnpm | 30ms | 32.1× faster |
| bnpm (global store) | 34ms | 28.3× faster |
| aube | 94ms | 10.2× faster |
| deno | 171ms | 5.6× faster |
| yarn (zpm) | 384ms | 2.5× faster |
| pnpm | 481ms | 2.00× faster |
| vlt | 685ms | 1.40× faster |
| upm | 804ms | 1.20× faster |
| npm | 961ms | baseline |
| yarn (berry) | 1.49s | 1.55× slower |
| yarn | 2.23s | 2.3× slower |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 10ms | 48.7× faster |
| bnpm | 13ms | 36.0× faster |
| bnpm (global store) | 14ms | 33.7× faster |
| aube | 40ms | 11.5× faster |
| pnpm | 218ms | 2.1× faster |
| deno | 262ms | 1.77× faster |
| vlt | 375ms | 1.24× faster |
| upm | 440ms | 1.05× faster |
| npm | 463ms | baseline |
| yarn (zpm) | 579ms | 1.25× slower |
| yarn (berry) | 1.02s | 2.2× slower |
| yarn | 1.14s | 2.5× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 12ms | 47.9× faster |
| bnpm | 15ms | 39.1× faster |
| bnpm (global store) | 16ms | 36.0× faster |
| aube | 52ms | 11.2× faster |
| deno | 129ms | 4.5× faster |
| yarn (zpm) | 201ms | 2.9× faster |
| pnpm | 254ms | 2.3× faster |
| upm | 376ms | 1.54× faster |
| vlt | 474ms | 1.22× faster |
| npm | 578ms | baseline |
| yarn (berry) | 828ms | 1.43× slower |
| yarn | 1.12s | 1.93× slower |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 5ms | 64.1× faster |
| bnpm (global store) | 6ms | 58.0× faster |
| bnpm | 7ms | 52.0× faster |
| aube | 25ms | 14.1× faster |
| deno | 49ms | 7.0× faster |
| pnpm | 80ms | 4.3× faster |
| upm | 118ms | 3.0× faster |
| yarn (zpm) | 188ms | 1.85× faster |
| vlt | 214ms | 1.63× faster |
| npm | 348ms | baseline |
| yarn | 427ms | 1.23× slower |
| yarn (berry) | 599ms | 1.72× slower |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 9ms | 53.2× faster |
| bnpm | 13ms | 38.0× faster |
| bnpm (global store) | 14ms | 35.7× faster |
| aube | 46ms | 10.9× faster |
| deno | 175ms | 2.9× faster |
| pnpm | 204ms | 2.5× faster |
| yarn (zpm) | 219ms | 2.3× faster |
| upm | 318ms | 1.58× faster |
| vlt | 365ms | 1.37× faster |
| npm | 501ms | baseline |
| yarn (berry) | 952ms | 1.90× slower |
| yarn | 1.02s | 2.0× slower |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 0.008 | 0.043 | 0.021 | 0.01 | 0.012 | 0.005 | 0.009 |
| bnpm | 0.011 | 0.059 | 0.03 | 0.013 | 0.015 | 0.007 | 0.013 |
| bnpm (global store) | 0.012 | 0.108 | 0.034 | 0.014 | 0.016 | 0.006 | 0.014 |
| aube | 0.04 | 0.35 | 0.094 | 0.04 | 0.052 | 0.025 | 0.046 |
| deno | 0.078 | 0.558 | 0.171 | 0.262 | 0.129 | 0.049 | 0.175 |
| vlt | 0.301 | 1.106 | 0.685 | 0.375 | 0.474 | 0.214 | 0.365 |
| pnpm | 0.143 | 2.405 | 0.481 | 0.218 | 0.254 | 0.08 | 0.204 |
| upm | 0.298 | 1.988 | 0.804 | 0.44 | 0.376 | 0.118 | 0.318 |
| yarn (zpm) | 0.113 | 2.759 | 0.384 | 0.579 | 0.201 | 0.188 | 0.219 |
| npm | 0.399 | 1.686 | 0.961 | 0.463 | 0.578 | 0.348 | 0.501 |
| yarn (berry) | 0.592 | 3.248 | 1.492 | 1.016 | 0.828 | 0.599 | 0.952 |
| yarn | 0.809 | 6.951 | 2.23 | 1.141 | 1.117 | 0.427 | 1.025 |

## Per-package install time

Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.

### Per-package time by tool

Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.

| Tool | Per package | Against npm |
| --- | --- | --- |
| bun | 0.0ms | 54.1× faster |
| bnpm | 0.0ms | 40.2× faster |
| bnpm (global store) | 0.0ms | 36.6× faster |
| aube | 0.2ms | 10.6× faster |
| deno | 0.4ms | 4.2× faster |
| pnpm | 0.8ms | 2.4× faster |
| yarn (zpm) | 1.0ms | 1.74× faster |
| upm | 1.1ms | 1.63× faster |
| vlt | 1.3ms | 1.41× faster |
| npm | 1.8ms | baseline |
| yarn (berry) | 3.2ms | 1.74× slower |
| yarn | 3.3ms | 1.85× slower |

### Per-package time data

Milliseconds per installed package, per fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 0.03 | 0.03 | 0.01 | 0.03 | 0.03 | 0.09 | 0.02 |
| bnpm | 0.04 | 0.04 | 0.02 | 0.04 | 0.03 | 0.12 | 0.03 |
| bnpm (global store) | 0.04 | 0.07 | 0.03 | 0.04 | 0.04 | 0.10 | 0.03 |
| aube | 0.14 | 0.22 | 0.07 | 0.11 | 0.12 | 0.42 | 0.11 |
| deno | 0.28 | 0.36 | 0.13 | 0.73 | 0.29 | 0.84 | 0.40 |
| vlt | 1.09 | 0.69 | 0.51 | 1.05 | 1.08 | 3.69 | 0.85 |
| pnpm | 0.52 | 1.35 | 0.36 | 0.61 | 0.57 | 1.38 | 0.47 |
| upm | 1.08 | 1.21 | 0.59 | 1.24 | 0.86 | 2.03 | 0.73 |
| yarn (zpm) | 0.41 | 0.98 | 0.25 | 1.59 | 0.42 | 3.13 | 0.48 |
| npm | 1.44 | 0.90 | 0.66 | 1.28 | 1.28 | 6.00 | 1.10 |
| yarn (berry) | 2.14 | 1.71 | 1.09 | 2.81 | 1.85 | 10.33 | 2.14 |
| yarn | 2.90 | 3.79 | 1.60 | 3.13 | 2.48 | 7.24 | 2.28 |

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
| vlt | 277 | 1599 | 1345 | 355 | 438 | 58 | 432 |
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

