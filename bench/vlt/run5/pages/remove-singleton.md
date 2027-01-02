---
title: "Package managers — vltpkg/benchmarks with bnpm 0.4.4"
scenario: "remove-singleton"
---

1. [vltpkg/benchmarks with bnpm 0.4.4](README.md)
2. Package managers
3. remove-singleton

remove-singleton

# `bun` is fastest at 16ms, 42.8× faster than `npm`.

Remove that zero-dependency package again from an installed project that has it.

Mean install time across 7 fixtures, from the run of 2027-01-02 (run 5) on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

- Run: 2027-01-02 (run 5), one run (no trend window).
- Measured: mean install time across 7 fixtures, on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 16ms

bun

**Against npm**: 42.8×

faster, on the mean

**Fixtures won**: 7 / 7

where bun was fastest outright

**Spread**: 127.8×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added twice: its default layout (bnpm) and its opt-in global store (bnpm (global store), the same binary with --global-store); every result file is in bench/vlt/run5/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bun | bun | 0.016 | 4.6% | 42.8× faster | 7/7 | 1.5.0 |
| 2 | bnpm | bnpm | 0.026 | 3.4% | 26.8× faster | 7/7 | 0.4.4 (Blood 0.0.30) |
| 3 | bnpm (global store) | bnpmgvs | 0.038 | 64.8% | 18.0× faster | 7/7 | 0.4.4, --global-store |
| 4 | aube | aube | 0.089 | 78.3% | 7.7× faster | 7/7 | 2.14.0 |
| 5 | deno | deno | 0.218 | 20.4% | 3.2× faster | 7/7 | 2.9.10 |
| 6 | yarn (zpm) | zpm | 0.439 | 21.3% | 1.57× faster | 7/7 | 6.0.0-rc.20 |
| 7 | pnpm | pnpm | 0.517 | 5.6% | 1.33× faster | 7/7 | 12.31.0 |
| 8 | vlt | vlt | 0.521 | 9.9% | 1.32× faster | 7/7 | 1.10.1 |
| 9 | upm | upm | 0.663 | 2.0% | 1.04× faster | 7/7 | 1.5.1 |
| 10 | npm | npm | 0.688 | 6.7% | baseline | 7/7 | 12.2.3 |
| 11 | yarn (berry) | berry | 1.294 | 2.4% | 1.88× slower | 7/7 | 4.19.0 |
| 12 | yarn | yarn | 2.055 | 3.5% | 3.0× slower | 7/7 | 1.22.22 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 16ms | 42.8× faster |
| bnpm | 26ms | 26.8× faster |
| bnpm (global store) | 38ms | 18.0× faster |
| aube | 89ms | 7.7× faster |
| deno | 218ms | 3.2× faster |
| yarn (zpm) | 439ms | 1.57× faster |
| pnpm | 517ms | 1.33× faster |
| vlt | 521ms | 1.32× faster |
| upm | 663ms | 1.04× faster |
| npm | 688ms | baseline |
| yarn (berry) | 1.29s | 1.88× slower |
| yarn | 2.06s | 3.0× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 8ms | 53.5× faster |
| bnpm | 11ms | 36.7× faster |
| bnpm (global store) | 12ms | 35.0× faster |
| aube | 39ms | 10.7× faster |
| deno | 75ms | 5.6× faster |
| pnpm | 92ms | 4.6× faster |
| yarn (zpm) | 113ms | 3.7× faster |
| upm | 289ms | 1.46× faster |
| vlt | 296ms | 1.43× faster |
| npm | 422ms | baseline |
| yarn (berry) | 601ms | 1.42× slower |
| yarn | 792ms | 1.88× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 46ms | 35.5× faster |
| bnpm | 83ms | 19.7× faster |
| bnpm (global store) | 162ms | 10.1× faster |
| aube | 313ms | 5.2× faster |
| deno | 625ms | 2.6× faster |
| vlt | 1.15s | 1.42× faster |
| yarn (zpm) | 1.45s | 1.13× faster |
| npm | 1.64s | baseline |
| upm | 2.13s | 1.30× slower |
| pnpm | 2.67s | 1.63× slower |
| yarn (berry) | 3.44s | 2.1× slower |
| yarn | 7.49s | 4.6× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 24ms | 40.2× faster |
| bnpm | 33ms | 28.5× faster |
| bnpm (global store) | 38ms | 24.7× faster |
| aube | 101ms | 9.3× faster |
| deno | 188ms | 5.0× faster |
| pnpm | 300ms | 3.1× faster |
| yarn (zpm) | 366ms | 2.6× faster |
| vlt | 773ms | 1.22× faster |
| upm | 903ms | 1.05× faster |
| npm | 944ms | baseline |
| yarn (berry) | 1.69s | 1.79× slower |
| yarn | 2.49s | 2.6× slower |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 9ms | 56.4× faster |
| bnpm (global store) | 14ms | 36.0× faster |
| bnpm | 14ms | 35.9× faster |
| aube | 41ms | 12.0× faster |
| pnpm | 114ms | 4.3× faster |
| deno | 254ms | 1.92× faster |
| vlt | 336ms | 1.45× faster |
| upm | 436ms | 1.12× faster |
| npm | 487ms | baseline |
| yarn (zpm) | 552ms | 1.13× slower |
| yarn (berry) | 997ms | 2.0× slower |
| yarn | 1.11s | 2.3× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 11ms | 48.8× faster |
| bnpm | 16ms | 32.1× faster |
| bnpm (global store) | 18ms | 29.5× faster |
| aube | 54ms | 9.5× faster |
| deno | 130ms | 4.0× faster |
| yarn (zpm) | 203ms | 2.5× faster |
| pnpm | 250ms | 2.1× faster |
| upm | 382ms | 1.36× faster |
| vlt | 467ms | 1.11× faster |
| npm | 517ms | baseline |
| yarn (berry) | 814ms | 1.57× slower |
| yarn | 1.03s | 1.98× slower |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 5ms | 61.0× faster |
| bnpm (global store) | 6ms | 47.1× faster |
| bnpm | 6ms | 45.4× faster |
| aube | 24ms | 12.0× faster |
| deno | 47ms | 6.2× faster |
| pnpm | 53ms | 5.4× faster |
| upm | 114ms | 2.5× faster |
| yarn (zpm) | 144ms | 2.0× faster |
| vlt | 197ms | 1.47× faster |
| npm | 290ms | baseline |
| yarn | 368ms | 1.27× slower |
| yarn (berry) | 492ms | 1.70× slower |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 11ms | 46.3× faster |
| bnpm | 16ms | 32.1× faster |
| bnpm (global store) | 18ms | 29.0× faster |
| aube | 53ms | 9.7× faster |
| pnpm | 137ms | 3.8× faster |
| deno | 204ms | 2.5× faster |
| yarn (zpm) | 240ms | 2.2× faster |
| upm | 388ms | 1.33× faster |
| vlt | 422ms | 1.23× faster |
| npm | 517ms | baseline |
| yarn (berry) | 1.02s | 1.98× slower |
| yarn | 1.11s | 2.1× slower |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 0.008 | 0.046 | 0.024 | 0.009 | 0.011 | 0.005 | 0.011 |
| bnpm | 0.011 | 0.083 | 0.033 | 0.014 | 0.016 | 0.006 | 0.016 |
| bnpm (global store) | 0.012 | 0.162 | 0.038 | 0.014 | 0.018 | 0.006 | 0.018 |
| aube | 0.039 | 0.313 | 0.101 | 0.041 | 0.054 | 0.024 | 0.053 |
| deno | 0.075 | 0.625 | 0.188 | 0.254 | 0.13 | 0.047 | 0.204 |
| yarn (zpm) | 0.113 | 1.452 | 0.366 | 0.552 | 0.203 | 0.144 | 0.24 |
| pnpm | 0.092 | 2.671 | 0.3 | 0.114 | 0.25 | 0.053 | 0.137 |
| vlt | 0.296 | 1.155 | 0.773 | 0.336 | 0.467 | 0.197 | 0.422 |
| upm | 0.289 | 2.128 | 0.903 | 0.436 | 0.382 | 0.114 | 0.388 |
| npm | 0.422 | 1.636 | 0.944 | 0.487 | 0.517 | 0.29 | 0.517 |
| yarn (berry) | 0.601 | 3.443 | 1.686 | 0.997 | 0.814 | 0.492 | 1.023 |
| yarn | 0.792 | 7.489 | 2.494 | 1.108 | 1.026 | 0.368 | 1.108 |

## Per-package install time

Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.

### Per-package time by tool

Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.

| Tool | Per package | Against npm |
| --- | --- | --- |
| bun | 0.0ms | 52.2× faster |
| bnpm | 0.0ms | 34.8× faster |
| bnpm (global store) | 0.1ms | 30.0× faster |
| aube | 0.2ms | 9.8× faster |
| deno | 0.4ms | 3.8× faster |
| pnpm | 0.6ms | 2.8× faster |
| yarn (zpm) | 0.9ms | 1.94× faster |
| upm | 1.1ms | 1.47× faster |
| vlt | 1.3ms | 1.33× faster |
| npm | 1.7ms | baseline |
| yarn (berry) | 3.0ms | 1.76× slower |
| yarn | 3.3ms | 1.94× slower |

### Per-package time data

Milliseconds per installed package, per fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 0.03 | 0.03 | 0.01 | 0.02 | 0.02 | 0.08 | 0.02 |
| bnpm | 0.04 | 0.05 | 0.02 | 0.04 | 0.04 | 0.11 | 0.04 |
| bnpm (global store) | 0.04 | 0.09 | 0.03 | 0.04 | 0.04 | 0.11 | 0.04 |
| aube | 0.14 | 0.19 | 0.08 | 0.11 | 0.12 | 0.43 | 0.12 |
| deno | 0.27 | 0.40 | 0.14 | 0.71 | 0.29 | 0.82 | 0.48 |
| yarn (zpm) | 0.41 | 0.51 | 0.24 | 1.52 | 0.42 | 2.48 | 0.53 |
| pnpm | 0.33 | 1.49 | 0.22 | 0.32 | 0.56 | 0.95 | 0.32 |
| vlt | 1.07 | 0.72 | 0.57 | 0.95 | 1.07 | 3.52 | 0.98 |
| upm | 1.04 | 1.30 | 0.67 | 1.23 | 0.87 | 2.04 | 0.90 |
| npm | 1.52 | 0.87 | 0.65 | 1.34 | 1.15 | 5.18 | 1.14 |
| yarn (berry) | 2.18 | 1.81 | 1.23 | 2.75 | 1.82 | 8.78 | 2.29 |
| yarn | 2.84 | 4.08 | 1.79 | 3.04 | 2.27 | 6.46 | 2.46 |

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
| pnpm | 277 | 1788 | 1341 | 355 | 446 | 56 | 431 |
| vlt | 277 | 1599 | 1345 | 355 | 438 | 56 | 430 |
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

