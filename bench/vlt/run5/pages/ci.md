---
title: "Package managers — vltpkg/benchmarks with bnpm 0.4.4"
scenario: "ci"
---

1. [vltpkg/benchmarks with bnpm 0.4.4](README.md)
2. Package managers
3. ci

ci

# `bnpm (global store)` is fastest at 31ms, 206.6× faster than `npm`.

The tool's CI-oriented install — npm ci and its equivalents. Requires a lockfile and installs strictly from it.

Mean install time across 7 fixtures, from the run of 2027-01-02 (run 5) on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

- Run: 2027-01-02 (run 5), one run (no trend window).
- Measured: mean install time across 7 fixtures, on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 31ms

bnpm (global store)

**Against npm**: 206.6×

faster, on the mean

**Fixtures won**: 7 / 7

where bnpm (global store) was fastest outright

**Spread**: 421.2×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added twice: its default layout (bnpm) and its opt-in global store (bnpm (global store), the same binary with --global-store); every result file is in bench/vlt/run5/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bnpm (global store) | bnpmgvs | 0.031 | 5.6% | 206.6× faster | 7/7 | 0.4.4, --global-store |
| 2 | aube | aube | 0.086 | 3.0% | 75.8× faster | 7/7 | 2.14.0 |
| 3 | deno | deno | 0.862 | 9.1% | 7.5× faster | 7/7 | 2.9.10 |
| 4 | upm | upm | 0.893 | 18.8% | 7.3× faster | 7/7 | 1.5.1 |
| 5 | bun | bun | 0.931 | 14.1% | 7.0× faster | 7/7 | 1.5.0 |
| 6 | pnpm | pnpm | 1.018 | 21.1% | 6.4× faster | 7/7 | 12.31.0 |
| 7 | vlt | vlt | 1.028 | 7.6% | 6.3× faster | 7/7 | 1.10.1 |
| 8 | bnpm | bnpm | 1.093 | 27.2% | 5.9× faster | 7/7 | 0.4.4 (Blood 0.0.30) |
| 9 | yarn (zpm) | zpm | 2.836 | 8.2% | 2.3× faster | 7/7 | 6.0.0-rc.20 |
| 10 | yarn (berry) | berry | 4.805 | 3.0% | 1.35× faster | 7/7 | 4.19.0 |
| 11 | npm | npm | 6.493 | 0.9% | baseline | 7/7 | 12.2.3 |
| 12 | yarn | yarn | 13.233 | 8.1% | 2.0× slower | 7/7 | 1.22.22 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 31ms | 206.6× faster |
| aube | 86ms | 75.8× faster |
| deno | 862ms | 7.5× faster |
| upm | 893ms | 7.3× faster |
| bun | 931ms | 7.0× faster |
| pnpm | 1.02s | 6.4× faster |
| vlt | 1.03s | 6.3× faster |
| bnpm | 1.09s | 5.9× faster |
| yarn (zpm) | 2.84s | 2.3× faster |
| yarn (berry) | 4.8s | 1.35× faster |
| npm | 6.49s | baseline |
| yarn | 13.2s | 2.0× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 13ms | 156.0× faster |
| aube | 41ms | 49.9× faster |
| bun | 55ms | 37.1× faster |
| bnpm | 63ms | 32.1× faster |
| deno | 147ms | 13.8× faster |
| pnpm | 177ms | 11.5× faster |
| upm | 230ms | 8.8× faster |
| yarn (zpm) | 292ms | 7.0× faster |
| vlt | 321ms | 6.3× faster |
| yarn (berry) | 1.52s | 1.34× faster |
| npm | 2.03s | baseline |
| yarn | 2.94s | 1.45× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 102ms | 259.1× faster |
| aube | 187ms | 141.4× faster |
| upm | 4.23s | 6.2× faster |
| vlt | 4.51s | 5.9× faster |
| deno | 4.97s | 5.3× faster |
| pnpm | 5.45s | 4.8× faster |
| bun | 5.94s | 4.4× faster |
| bnpm | 6.97s | 3.8× faster |
| yarn (zpm) | 16.6s | 1.59× faster |
| yarn (berry) | 18.8s | 1.40× faster |
| npm | 26.4s | baseline |
| yarn | 61s | 2.3× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 47ms | 140.1× faster |
| aube | 99ms | 66.0× faster |
| bun | 280ms | 23.3× faster |
| bnpm | 327ms | 20.0× faster |
| deno | 444ms | 14.7× faster |
| pnpm | 707ms | 9.2× faster |
| upm | 777ms | 8.4× faster |
| vlt | 956ms | 6.8× faster |
| yarn (zpm) | 984ms | 6.6× faster |
| yarn (berry) | 4.8s | 1.36× faster |
| npm | 6.53s | baseline |
| yarn | 13.5s | 2.1× slower |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 16ms | 294.8× faster |
| bun | 97ms | 47.6× faster |
| bnpm | 115ms | 40.0× faster |
| aube | 159ms | 29.0× faster |
| deno | 180ms | 25.6× faster |
| pnpm | 270ms | 17.1× faster |
| upm | 339ms | 13.6× faster |
| vlt | 425ms | 10.9× faster |
| yarn (zpm) | 912ms | 5.1× faster |
| yarn (berry) | 3.38s | 1.37× faster |
| npm | 4.62s | baseline |
| yarn | 7.18s | 1.56× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 18ms | 141.4× faster |
| aube | 38ms | 65.4× faster |
| bun | 63ms | 39.2× faster |
| bnpm | 76ms | 32.7× faster |
| deno | 131ms | 19.0× faster |
| pnpm | 225ms | 11.0× faster |
| upm | 271ms | 9.1× faster |
| yarn (zpm) | 404ms | 6.1× faster |
| vlt | 405ms | 6.1× faster |
| yarn (berry) | 1.96s | 1.27× faster |
| npm | 2.48s | baseline |
| yarn | 3.68s | 1.48× slower |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 6ms | 123.9× faster |
| bun | 12ms | 63.2× faster |
| bnpm | 13ms | 56.3× faster |
| aube | 22ms | 33.6× faster |
| deno | 27ms | 27.4× faster |
| pnpm | 59ms | 12.7× faster |
| upm | 93ms | 8.1× faster |
| vlt | 174ms | 4.3× faster |
| yarn (zpm) | 194ms | 3.9× faster |
| yarn | 514ms | 1.46× faster |
| npm | 753ms | baseline |
| yarn (berry) | 847ms | 1.13× slower |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 19ms | 138.0× faster |
| aube | 54ms | 49.1× faster |
| bun | 71ms | 37.2× faster |
| bnpm | 87ms | 30.3× faster |
| deno | 137ms | 19.3× faster |
| pnpm | 238ms | 11.1× faster |
| upm | 310ms | 8.5× faster |
| vlt | 404ms | 6.6× faster |
| yarn (zpm) | 469ms | 5.7× faster |
| yarn (berry) | 2.34s | 1.13× faster |
| npm | 2.65s | baseline |
| yarn | 3.79s | 1.43× slower |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 0.013 | 0.102 | 0.047 | 0.016 | 0.018 | 0.006 | 0.019 |
| aube | 0.041 | 0.187 | 0.099 | 0.159 | 0.038 | 0.022 | 0.054 |
| deno | 0.147 | 4.97 | 0.444 | 0.18 | 0.131 | 0.027 | 0.137 |
| upm | 0.23 | 4.232 | 0.777 | 0.339 | 0.271 | 0.093 | 0.31 |
| bun | 0.055 | 5.936 | 0.28 | 0.097 | 0.063 | 0.012 | 0.071 |
| pnpm | 0.177 | 5.451 | 0.707 | 0.27 | 0.225 | 0.059 | 0.238 |
| vlt | 0.321 | 4.511 | 0.956 | 0.425 | 0.405 | 0.174 | 0.404 |
| bnpm | 0.063 | 6.971 | 0.327 | 0.115 | 0.076 | 0.013 | 0.087 |
| yarn (zpm) | 0.292 | 16.599 | 0.984 | 0.912 | 0.404 | 0.194 | 0.469 |
| yarn (berry) | 1.516 | 18.796 | 4.802 | 3.381 | 1.956 | 0.847 | 2.337 |
| npm | 2.032 | 26.39 | 6.528 | 4.617 | 2.481 | 0.753 | 2.648 |
| yarn | 2.94 | 61.029 | 13.501 | 7.18 | 3.676 | 0.514 | 3.789 |

## Per-package install time

Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.

### Per-package time by tool

Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.

| Tool | Per package | Against npm |
| --- | --- | --- |
| bnpm (global store) | 0.1ms | 167.7× faster |
| aube | 0.2ms | 45.4× faster |
| bun | 0.7ms | 13.6× faster |
| bnpm | 0.8ms | 11.6× faster |
| deno | 0.8ms | 11.2× faster |
| pnpm | 1.0ms | 8.9× faster |
| upm | 1.1ms | 8.0× faster |
| vlt | 1.5ms | 5.9× faster |
| yarn (zpm) | 2.2ms | 4.1× faster |
| yarn (berry) | 7.6ms | 1.20× faster |
| npm | 9.1ms | baseline |
| yarn | 14.1ms | 1.56× slower |

### Per-package time data

Milliseconds per installed package, per fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 0.05 | 0.06 | 0.03 | 0.04 | 0.04 | 0.11 | 0.04 |
| aube | 0.15 | 0.12 | 0.07 | 0.45 | 0.08 | 0.40 | 0.13 |
| deno | 0.53 | 3.19 | 0.33 | 0.50 | 0.29 | 0.48 | 0.32 |
| upm | 0.83 | 2.58 | 0.57 | 0.95 | 0.62 | 1.65 | 0.72 |
| bun | 0.20 | 3.52 | 0.18 | 0.27 | 0.14 | 0.21 | 0.16 |
| pnpm | 0.64 | 3.05 | 0.53 | 0.76 | 0.50 | 1.06 | 0.55 |
| vlt | 1.16 | 2.82 | 0.71 | 1.20 | 0.92 | 3.05 | 0.94 |
| bnpm | 0.23 | 4.05 | 0.24 | 0.33 | 0.17 | 0.24 | 0.20 |
| yarn (zpm) | 1.06 | 5.88 | 0.63 | 2.51 | 0.84 | 3.34 | 1.04 |
| yarn (berry) | 5.49 | 9.90 | 3.50 | 9.34 | 4.38 | 15.13 | 5.24 |
| npm | 7.34 | 14.06 | 4.47 | 12.72 | 5.50 | 13.44 | 5.85 |
| yarn | 10.54 | 33.22 | 9.71 | 19.67 | 8.15 | 9.02 | 8.42 |

## Install footprint

### Package count

Packages each tool installed, counted from the installed tree after the run.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 277 | 1723 | 1341 | 355 | 437 | 56 | 433 |
| aube | 277 | 1622 | 1342 | 355 | 447 | 56 | 429 |
| deno | 280 | 1559 | 1338 | 359 | 445 | 57 | 430 |
| upm | 277 | 1640 | 1352 | 355 | 437 | 56 | 433 |
| bun | 277 | 1688 | 1595 | 363 | 465 | 56 | 447 |
| pnpm | 277 | 1788 | 1341 | 355 | 446 | 56 | 431 |
| vlt | 277 | 1599 | 1345 | 355 | 440 | 57 | 430 |
| bnpm | 277 | 1723 | 1341 | 355 | 437 | 56 | 433 |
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

