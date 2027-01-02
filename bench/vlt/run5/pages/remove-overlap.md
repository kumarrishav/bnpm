---
title: "Package managers — vltpkg/benchmarks with bnpm 0.4.4"
scenario: "remove-overlap"
---

1. [vltpkg/benchmarks with bnpm 0.4.4](README.md)
2. Package managers
3. remove-overlap

remove-overlap

# `bun` is fastest at 18ms, 40.0× faster than `npm`.

Remove that overlapping package again; its shared dependencies must stay, only what it alone needed goes.

Mean install time across 7 fixtures, from the run of 2027-01-02 (run 5) on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

- Run: 2027-01-02 (run 5), one run (no trend window).
- Measured: mean install time across 7 fixtures, on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 18ms

bun

**Against npm**: 40.0×

faster, on the mean

**Fixtures won**: 7 / 7

where bun was fastest outright

**Spread**: 114.2×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added twice: its default layout (bnpm) and its opt-in global store (bnpm (global store), the same binary with --global-store); every result file is in bench/vlt/run5/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bun | bun | 0.018 | 41.8% | 40.0× faster | 7/7 | 1.5.0 |
| 2 | bnpm | bnpm | 0.025 | 2.1% | 28.4× faster | 7/7 | 0.4.4 (Blood 0.0.30) |
| 3 | bnpm (global store) | bnpmgvs | 0.037 | 68.3% | 18.9× faster | 7/7 | 0.4.4, --global-store |
| 4 | aube | aube | 0.076 | 16.8% | 9.3× faster | 7/7 | 2.14.0 |
| 5 | deno | deno | 0.204 | 10.7% | 3.5× faster | 7/7 | 2.9.10 |
| 6 | yarn (zpm) | zpm | 0.41 | 4.7% | 1.72× faster | 7/7 | 6.0.0-rc.20 |
| 7 | vlt | vlt | 0.504 | 5.4% | 1.40× faster | 7/7 | 1.10.1 |
| 8 | pnpm | pnpm | 0.578 | 15.2% | 1.22× faster | 7/7 | 12.31.0 |
| 9 | upm | upm | 0.642 | 2.3% | 1.10× faster | 7/7 | 1.5.1 |
| 10 | npm | npm | 0.706 | 2.7% | baseline | 7/7 | 12.2.3 |
| 11 | yarn (berry) | berry | 1.254 | 2.1% | 1.78× slower | 7/7 | 4.19.0 |
| 12 | yarn | yarn | 2.014 | 3.9% | 2.9× slower | 7/7 | 1.22.22 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 18ms | 40.0× faster |
| bnpm | 25ms | 28.4× faster |
| bnpm (global store) | 37ms | 18.9× faster |
| aube | 76ms | 9.3× faster |
| deno | 204ms | 3.5× faster |
| yarn (zpm) | 410ms | 1.72× faster |
| vlt | 504ms | 1.40× faster |
| pnpm | 578ms | 1.22× faster |
| upm | 642ms | 1.10× faster |
| npm | 706ms | baseline |
| yarn (berry) | 1.25s | 1.78× slower |
| yarn | 2.01s | 2.9× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 8ms | 50.0× faster |
| bnpm | 11ms | 37.7× faster |
| bnpm (global store) | 12ms | 35.7× faster |
| aube | 38ms | 10.9× faster |
| deno | 72ms | 5.7× faster |
| yarn (zpm) | 107ms | 3.9× faster |
| pnpm | 127ms | 3.3× faster |
| upm | 271ms | 1.52× faster |
| vlt | 286ms | 1.44× faster |
| npm | 412ms | baseline |
| yarn (berry) | 562ms | 1.36× slower |
| yarn | 754ms | 1.83× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 55ms | 28.4× faster |
| bnpm | 78ms | 20.0× faster |
| bnpm (global store) | 159ms | 9.8× faster |
| aube | 199ms | 7.9× faster |
| deno | 546ms | 2.9× faster |
| vlt | 1.05s | 1.50× faster |
| yarn (zpm) | 1.26s | 1.24× faster |
| npm | 1.57s | baseline |
| upm | 2.01s | 1.28× slower |
| pnpm | 2.6s | 1.66× slower |
| yarn (berry) | 3.25s | 2.1× slower |
| yarn | 7.16s | 4.6× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 24ms | 45.6× faster |
| bnpm | 34ms | 31.7× faster |
| bnpm (global store) | 38ms | 28.4× faster |
| aube | 110ms | 9.8× faster |
| deno | 185ms | 5.8× faster |
| yarn (zpm) | 382ms | 2.8× faster |
| pnpm | 511ms | 2.1× faster |
| vlt | 790ms | 1.36× faster |
| upm | 935ms | 1.15× faster |
| npm | 1.08s | baseline |
| yarn (berry) | 1.7s | 1.58× slower |
| yarn | 2.5s | 2.3× slower |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 9ms | 55.9× faster |
| bnpm | 13ms | 37.6× faster |
| bnpm (global store) | 14ms | 35.2× faster |
| aube | 48ms | 10.1× faster |
| deno | 253ms | 1.91× faster |
| pnpm | 263ms | 1.84× faster |
| vlt | 335ms | 1.45× faster |
| upm | 434ms | 1.11× faster |
| npm | 484ms | baseline |
| yarn (zpm) | 536ms | 1.11× slower |
| yarn (berry) | 982ms | 2.0× slower |
| yarn | 1.12s | 2.3× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 11ms | 45.7× faster |
| bnpm | 15ms | 34.7× faster |
| bnpm (global store) | 16ms | 33.1× faster |
| aube | 48ms | 10.7× faster |
| deno | 120ms | 4.3× faster |
| yarn (zpm) | 199ms | 2.6× faster |
| pnpm | 229ms | 2.3× faster |
| upm | 345ms | 1.50× faster |
| vlt | 435ms | 1.19× faster |
| npm | 519ms | baseline |
| yarn (berry) | 754ms | 1.45× slower |
| yarn | 1.04s | 2.0× slower |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 5ms | 57.2× faster |
| bnpm (global store) | 6ms | 47.5× faster |
| bnpm | 7ms | 41.6× faster |
| aube | 24ms | 12.0× faster |
| deno | 48ms | 6.0× faster |
| pnpm | 70ms | 4.1× faster |
| upm | 115ms | 2.5× faster |
| yarn (zpm) | 146ms | 1.98× faster |
| vlt | 200ms | 1.44× faster |
| npm | 288ms | baseline |
| yarn | 382ms | 1.32× slower |
| yarn (berry) | 505ms | 1.75× slower |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 11ms | 51.9× faster |
| bnpm | 16ms | 36.9× faster |
| bnpm (global store) | 17ms | 35.1× faster |
| aube | 64ms | 9.2× faster |
| deno | 203ms | 2.9× faster |
| yarn (zpm) | 240ms | 2.5× faster |
| pnpm | 243ms | 2.4× faster |
| upm | 382ms | 1.55× faster |
| vlt | 433ms | 1.37× faster |
| npm | 591ms | baseline |
| yarn (berry) | 1.03s | 1.74× slower |
| yarn | 1.13s | 1.92× slower |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 0.008 | 0.055 | 0.024 | 0.009 | 0.011 | 0.005 | 0.011 |
| bnpm | 0.011 | 0.078 | 0.034 | 0.013 | 0.015 | 0.007 | 0.016 |
| bnpm (global store) | 0.012 | 0.159 | 0.038 | 0.014 | 0.016 | 0.006 | 0.017 |
| aube | 0.038 | 0.199 | 0.11 | 0.048 | 0.048 | 0.024 | 0.064 |
| deno | 0.072 | 0.546 | 0.185 | 0.253 | 0.12 | 0.048 | 0.203 |
| yarn (zpm) | 0.107 | 1.261 | 0.382 | 0.536 | 0.199 | 0.146 | 0.24 |
| vlt | 0.286 | 1.046 | 0.79 | 0.335 | 0.435 | 0.2 | 0.433 |
| pnpm | 0.127 | 2.604 | 0.511 | 0.263 | 0.229 | 0.07 | 0.243 |
| upm | 0.271 | 2.015 | 0.935 | 0.434 | 0.345 | 0.115 | 0.382 |
| npm | 0.412 | 1.569 | 1.077 | 0.484 | 0.519 | 0.288 | 0.591 |
| yarn (berry) | 0.562 | 3.249 | 1.698 | 0.982 | 0.754 | 0.505 | 1.028 |
| yarn | 0.754 | 7.158 | 2.503 | 1.121 | 1.045 | 0.382 | 1.135 |

## Per-package install time

Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.

### Per-package time by tool

Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.

| Tool | Per package | Against npm |
| --- | --- | --- |
| bun | 0.0ms | 49.8× faster |
| bnpm | 0.0ms | 35.1× faster |
| bnpm (global store) | 0.1ms | 31.2× faster |
| aube | 0.2ms | 10.3× faster |
| deno | 0.4ms | 3.9× faster |
| pnpm | 0.8ms | 2.2× faster |
| yarn (zpm) | 0.9ms | 2.00× faster |
| upm | 1.1ms | 1.53× faster |
| vlt | 1.3ms | 1.36× faster |
| npm | 1.7ms | baseline |
| yarn (berry) | 3.0ms | 1.73× slower |
| yarn | 3.3ms | 1.92× slower |

### Per-package time data

Milliseconds per installed package, per fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 0.03 | 0.03 | 0.01 | 0.02 | 0.02 | 0.09 | 0.03 |
| bnpm | 0.04 | 0.05 | 0.03 | 0.04 | 0.03 | 0.12 | 0.04 |
| bnpm (global store) | 0.04 | 0.09 | 0.03 | 0.04 | 0.04 | 0.11 | 0.04 |
| aube | 0.14 | 0.12 | 0.08 | 0.13 | 0.11 | 0.43 | 0.15 |
| deno | 0.26 | 0.35 | 0.14 | 0.71 | 0.27 | 0.84 | 0.47 |
| yarn (zpm) | 0.39 | 0.45 | 0.25 | 1.48 | 0.41 | 2.51 | 0.53 |
| vlt | 1.03 | 0.65 | 0.59 | 0.94 | 0.99 | 3.57 | 1.01 |
| pnpm | 0.46 | 1.46 | 0.38 | 0.74 | 0.51 | 1.26 | 0.56 |
| upm | 0.98 | 1.23 | 0.69 | 1.22 | 0.79 | 2.06 | 0.88 |
| npm | 1.49 | 0.84 | 0.74 | 1.33 | 1.15 | 5.15 | 1.31 |
| yarn (berry) | 2.04 | 1.71 | 1.24 | 2.71 | 1.69 | 9.02 | 2.30 |
| yarn | 2.70 | 3.90 | 1.80 | 3.07 | 2.32 | 6.69 | 2.52 |

## Install footprint

### Package count

Packages each tool installed, counted from the installed tree after the run.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 277 | 1688 | 1595 | 363 | 465 | 56 | 447 |
| bnpm | 277 | 1723 | 1341 | 355 | 437 | 56 | 433 |
| bnpm (global store) | 277 | 1723 | 1341 | 355 | 437 | 56 | 433 |
| aube | 277 | 1622 | 1342 | 355 | 447 | 56 | 429 |
| deno | 280 | 1559 | 1338 | 359 | 444 | 57 | 430 |
| yarn (zpm) | 276 | 2822 | 1552 | 363 | 483 | 58 | 452 |
| vlt | 277 | 1599 | 1345 | 355 | 438 | 56 | 430 |
| pnpm | 277 | 1788 | 1341 | 355 | 446 | 56 | 431 |
| upm | 277 | 1640 | 1352 | 355 | 437 | 56 | 433 |
| npm | 277 | 1877 | 1461 | 363 | 451 | 56 | 453 |
| yarn (berry) | 276 | 1899 | 1373 | 362 | 447 | 56 | 446 |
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

