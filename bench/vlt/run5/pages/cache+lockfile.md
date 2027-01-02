---
title: "Package managers — vltpkg/benchmarks with bnpm 0.4.4"
scenario: "cache+lockfile"
---

1. [vltpkg/benchmarks with bnpm 0.4.4](README.md)
2. Package managers
3. cache+lockfile

cache+lockfile

# `bnpm (global store)` is fastest at 30ms, 214.7× faster than `npm`.

Cache and lockfile both warm. No node_modules to reuse.

Mean install time across 7 fixtures, from the run of 2027-01-02 (run 5) on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

- Run: 2027-01-02 (run 5), one run (no trend window).
- Measured: mean install time across 7 fixtures, on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 30ms

bnpm (global store)

**Against npm**: 214.7×

faster, on the mean

**Fixtures won**: 7 / 7

where bnpm (global store) was fastest outright

**Spread**: 415.5×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added twice: its default layout (bnpm) and its opt-in global store (bnpm (global store), the same binary with --global-store); every result file is in bench/vlt/run5/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bnpm (global store) | bnpmgvs | 0.03 | 2.7% | 214.7× faster | 7/7 | 0.4.4, --global-store |
| 2 | aube | aube | 0.135 | 70.5% | 48.3× faster | 7/7 | 2.14.0 |
| 3 | deno | deno | 0.853 | 34.1% | 7.6× faster | 7/7 | 2.9.10 |
| 4 | upm | upm | 0.881 | 19.2% | 7.4× faster | 7/7 | 1.5.1 |
| 5 | bun | bun | 0.893 | 41.9% | 7.3× faster | 7/7 | 1.5.0 |
| 6 | vlt | vlt | 0.996 | 10.0% | 6.5× faster | 7/7 | 1.10.1 |
| 7 | bnpm | bnpm | 1.02 | 8.3% | 6.4× faster | 7/7 | 0.4.4 (Blood 0.0.30) |
| 8 | pnpm | pnpm | 1.108 | 21.3% | 5.9× faster | 7/7 | 12.31.0 |
| 9 | yarn (zpm) | zpm | 2.883 | 10.1% | 2.3× faster | 7/7 | 6.0.0-rc.20 |
| 10 | yarn (berry) | berry | 4.904 | 12.3% | 1.33× faster | 7/7 | 4.19.0 |
| 11 | npm | npm | 6.518 | 1.6% | baseline | 7/7 | 12.2.3 |
| 12 | yarn | yarn | 12.612 | 15.3% | 1.93× slower | 7/7 | 1.22.22 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 30ms | 214.7× faster |
| aube | 135ms | 48.3× faster |
| deno | 853ms | 7.6× faster |
| upm | 881ms | 7.4× faster |
| bun | 893ms | 7.3× faster |
| vlt | 996ms | 6.5× faster |
| bnpm | 1.02s | 6.4× faster |
| pnpm | 1.11s | 5.9× faster |
| yarn (zpm) | 2.88s | 2.3× faster |
| yarn (berry) | 4.9s | 1.33× faster |
| npm | 6.52s | baseline |
| yarn | 12.6s | 1.93× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 14ms | 153.2× faster |
| aube | 43ms | 51.0× faster |
| bun | 60ms | 36.8× faster |
| bnpm | 70ms | 31.2× faster |
| deno | 112ms | 19.6× faster |
| pnpm | 196ms | 11.2× faster |
| upm | 243ms | 9.0× faster |
| yarn (zpm) | 307ms | 7.2× faster |
| vlt | 356ms | 6.2× faster |
| yarn (berry) | 1.59s | 1.38× faster |
| npm | 2.2s | baseline |
| yarn | 3.02s | 1.38× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 94ms | 280.1× faster |
| aube | 400ms | 65.7× faster |
| upm | 4.08s | 6.4× faster |
| vlt | 4.2s | 6.3× faster |
| deno | 4.92s | 5.3× faster |
| bun | 5.65s | 4.7× faster |
| pnpm | 6.03s | 4.4× faster |
| bnpm | 6.43s | 4.1× faster |
| yarn (zpm) | 16.9s | 1.56× faster |
| yarn (berry) | 19.5s | 1.35× faster |
| npm | 26.3s | baseline |
| yarn | 54.4s | 2.1× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 46ms | 144.3× faster |
| aube | 176ms | 37.3× faster |
| bun | 294ms | 22.4× faster |
| bnpm | 356ms | 18.5× faster |
| deno | 451ms | 14.6× faster |
| pnpm | 732ms | 9.0× faster |
| upm | 827ms | 8.0× faster |
| vlt | 993ms | 6.6× faster |
| yarn (zpm) | 1s | 6.6× faster |
| yarn (berry) | 4.77s | 1.38× faster |
| npm | 6.58s | baseline |
| yarn | 15.2s | 2.3× slower |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 16ms | 299.5× faster |
| bun | 97ms | 48.5× faster |
| bnpm | 109ms | 43.0× faster |
| deno | 190ms | 24.8× faster |
| aube | 208ms | 22.6× faster |
| pnpm | 270ms | 17.4× faster |
| upm | 334ms | 14.1× faster |
| vlt | 435ms | 10.8× faster |
| yarn (zpm) | 930ms | 5.1× faster |
| yarn (berry) | 3.4s | 1.38× faster |
| npm | 4.7s | baseline |
| yarn | 7.19s | 1.53× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 17ms | 140.8× faster |
| aube | 39ms | 63.1× faster |
| bun | 63ms | 39.2× faster |
| bnpm | 75ms | 32.8× faster |
| deno | 131ms | 18.8× faster |
| pnpm | 223ms | 11.0× faster |
| upm | 278ms | 8.8× faster |
| vlt | 382ms | 6.4× faster |
| yarn (zpm) | 396ms | 6.2× faster |
| yarn (berry) | 1.9s | 1.29× faster |
| npm | 2.46s | baseline |
| yarn | 4.19s | 1.71× slower |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 6ms | 121.4× faster |
| bun | 12ms | 63.1× faster |
| bnpm | 14ms | 56.2× faster |
| aube | 22ms | 34.1× faster |
| deno | 28ms | 27.5× faster |
| pnpm | 60ms | 12.6× faster |
| upm | 93ms | 8.2× faster |
| vlt | 181ms | 4.2× faster |
| yarn (zpm) | 196ms | 3.9× faster |
| yarn | 579ms | 1.31× faster |
| npm | 761ms | baseline |
| yarn (berry) | 841ms | 1.11× slower |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 19ms | 136.9× faster |
| aube | 55ms | 48.1× faster |
| bun | 74ms | 35.5× faster |
| bnpm | 84ms | 31.6× faster |
| deno | 144ms | 18.4× faster |
| pnpm | 240ms | 11.0× faster |
| upm | 312ms | 8.5× faster |
| vlt | 429ms | 6.2× faster |
| yarn (zpm) | 458ms | 5.8× faster |
| yarn (berry) | 2.35s | 1.12× faster |
| npm | 2.64s | baseline |
| yarn | 3.79s | 1.43× slower |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 0.014 | 0.094 | 0.046 | 0.016 | 0.017 | 0.006 | 0.019 |
| aube | 0.043 | 0.4 | 0.176 | 0.208 | 0.039 | 0.022 | 0.055 |
| deno | 0.112 | 4.915 | 0.451 | 0.19 | 0.131 | 0.028 | 0.144 |
| upm | 0.243 | 4.083 | 0.827 | 0.334 | 0.278 | 0.093 | 0.312 |
| bun | 0.06 | 5.651 | 0.294 | 0.097 | 0.063 | 0.012 | 0.074 |
| vlt | 0.356 | 4.196 | 0.993 | 0.435 | 0.382 | 0.181 | 0.429 |
| bnpm | 0.07 | 6.433 | 0.356 | 0.109 | 0.075 | 0.014 | 0.084 |
| pnpm | 0.196 | 6.035 | 0.732 | 0.27 | 0.223 | 0.06 | 0.24 |
| yarn (zpm) | 0.307 | 16.888 | 1.004 | 0.93 | 0.396 | 0.196 | 0.458 |
| yarn (berry) | 1.59 | 19.464 | 4.773 | 3.398 | 1.904 | 0.841 | 2.355 |
| npm | 2.196 | 26.291 | 6.58 | 4.7 | 2.456 | 0.761 | 2.642 |
| yarn | 3.024 | 54.351 | 15.161 | 7.187 | 4.193 | 0.579 | 3.791 |

## Per-package install time

Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.

### Per-package time by tool

Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.

| Tool | Per package | Against npm |
| --- | --- | --- |
| bnpm (global store) | 0.1ms | 168.7× faster |
| aube | 0.2ms | 37.1× faster |
| bun | 0.6ms | 14.2× faster |
| bnpm | 0.7ms | 12.4× faster |
| deno | 0.8ms | 11.6× faster |
| pnpm | 1.1ms | 8.5× faster |
| upm | 1.1ms | 8.1× faster |
| vlt | 1.6ms | 5.9× faster |
| yarn (zpm) | 2.2ms | 4.1× faster |
| yarn (berry) | 7.6ms | 1.20× faster |
| npm | 9.2ms | baseline |
| yarn | 14.1ms | 1.54× slower |

### Per-package time data

Milliseconds per installed package, per fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 0.05 | 0.05 | 0.03 | 0.04 | 0.04 | 0.11 | 0.04 |
| aube | 0.16 | 0.25 | 0.13 | 0.59 | 0.09 | 0.40 | 0.13 |
| deno | 0.40 | 3.15 | 0.34 | 0.53 | 0.29 | 0.49 | 0.33 |
| upm | 0.88 | 2.49 | 0.61 | 0.94 | 0.64 | 1.66 | 0.72 |
| bun | 0.22 | 3.35 | 0.18 | 0.27 | 0.13 | 0.22 | 0.17 |
| vlt | 1.29 | 2.62 | 0.74 | 1.22 | 0.87 | 3.17 | 1.00 |
| bnpm | 0.25 | 3.73 | 0.27 | 0.31 | 0.17 | 0.24 | 0.19 |
| pnpm | 0.71 | 3.38 | 0.55 | 0.76 | 0.50 | 1.08 | 0.56 |
| yarn (zpm) | 1.11 | 5.98 | 0.65 | 2.56 | 0.82 | 3.37 | 1.01 |
| yarn (berry) | 5.76 | 10.25 | 3.48 | 9.39 | 4.26 | 15.02 | 5.28 |
| npm | 7.93 | 14.01 | 4.50 | 12.95 | 5.45 | 13.59 | 5.83 |
| yarn | 10.84 | 29.59 | 10.91 | 19.69 | 9.30 | 10.16 | 8.42 |

## Install footprint

### Package count

Packages each tool installed, counted from the installed tree after the run.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 277 | 1723 | 1341 | 355 | 437 | 56 | 433 |
| aube | 277 | 1624 | 1342 | 355 | 447 | 56 | 429 |
| deno | 280 | 1559 | 1338 | 359 | 446 | 57 | 430 |
| upm | 277 | 1640 | 1352 | 355 | 437 | 56 | 433 |
| bun | 277 | 1688 | 1595 | 363 | 465 | 56 | 447 |
| vlt | 277 | 1599 | 1345 | 355 | 440 | 57 | 430 |
| bnpm | 277 | 1723 | 1341 | 355 | 437 | 56 | 433 |
| pnpm | 277 | 1788 | 1341 | 355 | 446 | 56 | 431 |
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

