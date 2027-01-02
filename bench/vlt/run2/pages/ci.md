---
title: "Package managers — vltpkg/benchmarks with bnpm 0.3.3"
scenario: "ci"
---

1. [vltpkg/benchmarks with bnpm 0.3.3](README.md)
2. Package managers
3. ci

ci

# `bnpm (global store)` is fastest at 35ms, 180.3× faster than `npm`.

The tool's CI-oriented install — npm ci and its equivalents. Requires a lockfile and installs strictly from it.

Mean install time across 7 fixtures, from the run of 2026-12-29 (run 2) on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

- Run: 2026-12-29 (run 2), one run (no trend window).
- Measured: mean install time across 7 fixtures, on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 35ms

bnpm (global store)

**Against npm**: 180.3×

faster, on the mean

**Fixtures won**: 7 / 7

where bnpm (global store) was fastest outright

**Spread**: 379.7×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added twice: its default layout (bnpm) and its opt-in global store (bnpm (global store), the same binary with --global-store); every result file is in bench/vlt/run2/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bnpm (global store) | bnpmgvs | 0.035 | 71.3% | 180.3× faster | 7/7 | 0.3.3, --global-store |
| 2 | aube | aube | 0.093 | 44.6% | 68.1× faster | 7/7 | 2.14.0 |
| 3 | bnpm | bnpm | 0.758 | 28.1% | 8.4× faster | 7/7 | 0.3.3 (Blood 0.0.26) |
| 4 | bun | bun | 0.871 | 2.9% | 7.3× faster | 7/7 | 1.5.0 |
| 5 | upm | upm | 0.901 | 2.5% | 7.0× faster | 7/7 | 1.5.1 |
| 6 | deno | deno | 0.94 | 1.4% | 6.8× faster | 7/7 | 2.9.10 |
| 7 | vlt | vlt | 0.954 | 25.9% | 6.7× faster | 7/7 | 1.10.1 |
| 8 | pnpm | pnpm | 1.042 | 11.3% | 6.1× faster | 7/7 | 12.31.0 |
| 9 | yarn (zpm) | zpm | 2.819 | 13.9% | 2.3× faster | 7/7 | 6.0.0-rc.20 |
| 10 | yarn (berry) | berry | 4.68 | 1.7% | 1.36× faster | 7/7 | 4.19.0 |
| 11 | npm | npm | 6.35 | 1.0% | baseline | 7/7 | 12.2.3 |
| 12 | yarn | yarn | 13.372 | 15.7% | 2.1× slower | 7/7 | 1.22.22 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 35ms | 180.3× faster |
| aube | 93ms | 68.1× faster |
| bnpm | 758ms | 8.4× faster |
| bun | 871ms | 7.3× faster |
| upm | 901ms | 7.0× faster |
| deno | 940ms | 6.8× faster |
| vlt | 954ms | 6.7× faster |
| pnpm | 1.04s | 6.1× faster |
| yarn (zpm) | 2.82s | 2.3× faster |
| yarn (berry) | 4.68s | 1.36× faster |
| npm | 6.35s | baseline |
| yarn | 13.4s | 2.1× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 14ms | 141.1× faster |
| aube | 39ms | 50.8× faster |
| bun | 55ms | 36.0× faster |
| bnpm | 65ms | 30.6× faster |
| deno | 100ms | 19.9× faster |
| pnpm | 188ms | 10.6× faster |
| upm | 232ms | 8.6× faster |
| yarn (zpm) | 290ms | 6.9× faster |
| vlt | 320ms | 6.2× faster |
| yarn (berry) | 1.52s | 1.31× faster |
| npm | 2s | baseline |
| yarn | 2.96s | 1.48× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 130ms | 200.5× faster |
| aube | 245ms | 106.0× faster |
| vlt | 4.09s | 6.4× faster |
| upm | 4.32s | 6.0× faster |
| bnpm | 4.67s | 5.6× faster |
| bun | 5.54s | 4.7× faster |
| deno | 5.6s | 4.6× faster |
| pnpm | 5.63s | 4.6× faster |
| yarn (zpm) | 16.5s | 1.57× faster |
| yarn (berry) | 18.2s | 1.43× faster |
| npm | 26s | baseline |
| yarn | 61.9s | 2.4× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 45ms | 130.7× faster |
| aube | 93ms | 63.2× faster |
| bun | 259ms | 22.8× faster |
| bnpm | 292ms | 20.2× faster |
| deno | 413ms | 14.3× faster |
| pnpm | 702ms | 8.4× faster |
| upm | 747ms | 7.9× faster |
| vlt | 873ms | 6.8× faster |
| yarn (zpm) | 930ms | 6.3× faster |
| yarn (berry) | 4.66s | 1.26× faster |
| npm | 5.9s | baseline |
| yarn | 13.5s | 2.3× slower |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 16ms | 300.9× faster |
| bun | 101ms | 47.0× faster |
| bnpm | 112ms | 42.3× faster |
| aube | 163ms | 29.0× faster |
| deno | 182ms | 26.0× faster |
| pnpm | 272ms | 17.4× faster |
| upm | 344ms | 13.7× faster |
| vlt | 424ms | 11.1× faster |
| yarn (zpm) | 930ms | 5.1× faster |
| yarn (berry) | 3.38s | 1.40× faster |
| npm | 4.73s | baseline |
| yarn | 7.14s | 1.51× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 19ms | 141.9× faster |
| aube | 42ms | 64.0× faster |
| bun | 67ms | 39.4× faster |
| bnpm | 77ms | 34.7× faster |
| deno | 135ms | 19.7× faster |
| pnpm | 237ms | 11.2× faster |
| upm | 293ms | 9.1× faster |
| yarn (zpm) | 424ms | 6.3× faster |
| vlt | 430ms | 6.2× faster |
| yarn (berry) | 2.05s | 1.30× faster |
| npm | 2.66s | baseline |
| yarn | 3.72s | 1.40× slower |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 7ms | 124.8× faster |
| bun | 14ms | 59.4× faster |
| bnpm | 15ms | 55.6× faster |
| aube | 24ms | 35.5× faster |
| deno | 30ms | 27.8× faster |
| pnpm | 65ms | 13.1× faster |
| upm | 102ms | 8.3× faster |
| vlt | 191ms | 4.4× faster |
| yarn (zpm) | 211ms | 4.0× faster |
| yarn | 573ms | 1.48× faster |
| npm | 847ms | baseline |
| yarn (berry) | 906ms | 1.07× slower |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 16ms | 141.6× faster |
| aube | 46ms | 50.7× faster |
| bun | 64ms | 36.1× faster |
| bnpm | 71ms | 32.5× faster |
| deno | 119ms | 19.4× faster |
| pnpm | 206ms | 11.3× faster |
| upm | 272ms | 8.5× faster |
| vlt | 352ms | 6.6× faster |
| yarn (zpm) | 408ms | 5.7× faster |
| yarn (berry) | 2.07s | 1.12× faster |
| npm | 2.32s | baseline |
| yarn | 3.81s | 1.64× slower |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 0.014 | 0.13 | 0.045 | 0.016 | 0.019 | 0.007 | 0.016 |
| aube | 0.039 | 0.245 | 0.093 | 0.163 | 0.042 | 0.024 | 0.046 |
| bnpm | 0.065 | 4.675 | 0.292 | 0.112 | 0.077 | 0.015 | 0.071 |
| bun | 0.055 | 5.536 | 0.259 | 0.101 | 0.067 | 0.014 | 0.064 |
| upm | 0.232 | 4.317 | 0.747 | 0.344 | 0.293 | 0.102 | 0.272 |
| deno | 0.1 | 5.597 | 0.413 | 0.182 | 0.135 | 0.03 | 0.119 |
| vlt | 0.32 | 4.087 | 0.873 | 0.424 | 0.43 | 0.191 | 0.352 |
| pnpm | 0.188 | 5.627 | 0.702 | 0.272 | 0.237 | 0.065 | 0.206 |
| yarn (zpm) | 0.29 | 16.538 | 0.93 | 0.93 | 0.424 | 0.211 | 0.408 |
| yarn (berry) | 1.522 | 18.172 | 4.665 | 3.378 | 2.048 | 0.906 | 2.069 |
| npm | 1.997 | 25.999 | 5.898 | 4.727 | 2.659 | 0.847 | 2.319 |
| yarn | 2.962 | 61.919 | 13.48 | 7.137 | 3.724 | 0.573 | 3.808 |

## Per-package install time

Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.

### Per-package time by tool

Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.

| Tool | Per package | Against npm |
| --- | --- | --- |
| bnpm (global store) | 0.1ms | 157.1× faster |
| aube | 0.2ms | 44.5× faster |
| bnpm | 0.6ms | 15.1× faster |
| bun | 0.6ms | 14.3× faster |
| deno | 0.8ms | 10.9× faster |
| pnpm | 1.0ms | 8.8× faster |
| upm | 1.1ms | 7.9× faster |
| vlt | 1.5ms | 6.0× faster |
| yarn (zpm) | 2.2ms | 4.1× faster |
| yarn (berry) | 7.5ms | 1.21× faster |
| npm | 9.1ms | baseline |
| yarn | 14.3ms | 1.57× slower |

### Per-package time data

Milliseconds per installed package, per fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 0.05 | 0.08 | 0.03 | 0.04 | 0.04 | 0.12 | 0.04 |
| aube | 0.14 | 0.15 | 0.07 | 0.46 | 0.09 | 0.41 | 0.11 |
| bnpm | 0.24 | 2.85 | 0.22 | 0.31 | 0.18 | 0.26 | 0.16 |
| bun | 0.20 | 3.28 | 0.16 | 0.28 | 0.15 | 0.25 | 0.14 |
| upm | 0.84 | 2.63 | 0.55 | 0.97 | 0.67 | 1.76 | 0.63 |
| deno | 0.36 | 3.59 | 0.31 | 0.51 | 0.30 | 0.52 | 0.28 |
| vlt | 1.15 | 2.56 | 0.65 | 1.19 | 0.98 | 3.23 | 0.82 |
| pnpm | 0.68 | 3.15 | 0.52 | 0.76 | 0.53 | 1.12 | 0.48 |
| yarn (zpm) | 1.05 | 5.87 | 0.60 | 2.56 | 0.88 | 3.52 | 0.90 |
| yarn (berry) | 5.52 | 9.58 | 3.40 | 9.33 | 4.57 | 15.63 | 4.65 |
| npm | 7.21 | 13.86 | 4.04 | 13.02 | 5.90 | 14.61 | 5.09 |
| yarn | 10.62 | 33.71 | 9.70 | 19.55 | 8.26 | 9.71 | 8.48 |

## Install footprint

### Package count

Packages each tool installed, counted from the installed tree after the run.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 277 | 1639 | 1341 | 355 | 437 | 58 | 435 |
| aube | 277 | 1622 | 1342 | 355 | 448 | 58 | 431 |
| bnpm | 277 | 1639 | 1341 | 355 | 437 | 58 | 435 |
| bun | 277 | 1688 | 1595 | 363 | 465 | 58 | 448 |
| upm | 277 | 1639 | 1352 | 355 | 438 | 58 | 435 |
| deno | 280 | 1559 | 1338 | 359 | 446 | 59 | 432 |
| vlt | 277 | 1599 | 1345 | 355 | 440 | 59 | 432 |
| pnpm | 277 | 1787 | 1341 | 355 | 447 | 58 | 433 |
| yarn (zpm) | 276 | 2817 | 1552 | 363 | 484 | 60 | 453 |
| yarn (berry) | 276 | 1897 | 1373 | 362 | 448 | 58 | 445 |
| npm | 277 | 1876 | 1461 | 363 | 451 | 58 | 456 |
| yarn | 279 | 1837 | 1390 | 365 | 451 | 59 | 449 |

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

