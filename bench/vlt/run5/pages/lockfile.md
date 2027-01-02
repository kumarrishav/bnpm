---
title: "Package managers — vltpkg/benchmarks with bnpm 0.4.4"
scenario: "lockfile"
---

1. [vltpkg/benchmarks with bnpm 0.4.4](README.md)
2. Package managers
3. lockfile

lockfile

# `bnpm (global store)` is fastest at 1.61s, 5.0× faster than `npm`.

A lockfile pins the graph, but nothing is cached and nothing is installed. Resolution is skipped; download is not.

Mean install time across 7 fixtures, from the run of 2027-01-02 (run 5) on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

- Run: 2027-01-02 (run 5), one run (no trend window).
- Measured: mean install time across 7 fixtures, on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 1.61s

bnpm (global store)

**Against npm**: 5.0×

faster, on the mean

**Fixtures won**: 4 / 7

where bnpm (global store) was fastest outright

**Spread**: 17.2×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added twice: its default layout (bnpm) and its opt-in global store (bnpm (global store), the same binary with --global-store); every result file is in bench/vlt/run5/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bnpm (global store) | bnpmgvs | 1.605 | 14.1% | 5.0× faster | 7/7 | 0.4.4, --global-store |
| 2 | bnpm | bnpm | 1.751 | 5.7% | 4.6× faster | 7/7 | 0.4.4 (Blood 0.0.30) |
| 3 | bun | bun | 1.817 | 19.8% | 4.4× faster | 7/7 | 1.5.0 |
| 4 | aube | aube | 2.123 | 14.6% | 3.8× faster | 7/7 | 2.14.0 |
| 5 | deno | deno | 2.751 | 4.8% | 2.9× faster | 7/7 | 2.9.10 |
| 6 | vlt | vlt | 3.362 | 16.7% | 2.4× faster | 7/7 | 1.10.1 |
| 7 | pnpm | pnpm | 4.034 | 6.6% | 2.00× faster | 7/7 | 12.31.0 |
| 8 | upm | upm | 4.465 | 5.7% | 1.81× faster | 7/7 | 1.5.1 |
| 9 | yarn (zpm) | zpm | 4.748 | 5.2% | 1.70× faster | 7/7 | 6.0.0-rc.20 |
| 10 | npm | npm | 8.066 | 2.4% | baseline | 7/7 | 12.2.3 |
| 11 | yarn (berry) | berry | 11.671 | 3.4% | 1.45× slower | 7/7 | 4.19.0 |
| 12 | yarn | yarn | 27.67 | 2.7% | 3.4× slower | 7/7 | 1.22.22 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 1.61s | 5.0× faster |
| bnpm | 1.75s | 4.6× faster |
| bun | 1.82s | 4.4× faster |
| aube | 2.12s | 3.8× faster |
| deno | 2.75s | 2.9× faster |
| vlt | 3.36s | 2.4× faster |
| pnpm | 4.03s | 2.00× faster |
| upm | 4.46s | 1.81× faster |
| yarn (zpm) | 4.75s | 1.70× faster |
| npm | 8.07s | baseline |
| yarn (berry) | 11.7s | 1.45× slower |
| yarn | 27.7s | 3.4× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 416ms | 7.8× faster |
| bnpm | 456ms | 7.1× faster |
| bun | 580ms | 5.6× faster |
| yarn (zpm) | 771ms | 4.2× faster |
| aube | 824ms | 3.9× faster |
| deno | 971ms | 3.3× faster |
| pnpm | 1.3s | 2.5× faster |
| vlt | 1.49s | 2.2× faster |
| upm | 1.69s | 1.91× faster |
| npm | 3.23s | baseline |
| yarn (berry) | 3.73s | 1.15× slower |
| yarn | 12.3s | 3.8× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 7.56s | 3.6× faster |
| bnpm | 8.16s | 3.4× faster |
| bun | 8.97s | 3.1× faster |
| aube | 8.98s | 3.1× faster |
| deno | 9.31s | 3.0× faster |
| vlt | 9.46s | 2.9× faster |
| pnpm | 15.7s | 1.76× faster |
| upm | 15.9s | 1.73× faster |
| yarn (zpm) | 25s | 1.10× faster |
| npm | 27.5s | baseline |
| yarn (berry) | 44.1s | 1.60× slower |
| yarn | 94.9s | 3.5× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 1.19s | 7.9× faster |
| bnpm (global store) | 1.19s | 7.9× faster |
| bnpm | 1.44s | 6.5× faster |
| aube | 1.86s | 5.0× faster |
| yarn (zpm) | 2.17s | 4.3× faster |
| pnpm | 3.35s | 2.8× faster |
| deno | 3.64s | 2.6× faster |
| vlt | 5.31s | 1.77× faster |
| upm | 5.69s | 1.65× faster |
| npm | 9.38s | baseline |
| yarn (berry) | 10.5s | 1.12× slower |
| yarn | 23.8s | 2.5× slower |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 786ms | 7.3× faster |
| bnpm (global store) | 866ms | 6.7× faster |
| bnpm | 912ms | 6.3× faster |
| aube | 1.24s | 4.6× faster |
| vlt | 2.22s | 2.6× faster |
| yarn (zpm) | 2.25s | 2.6× faster |
| deno | 2.41s | 2.4× faster |
| upm | 3.1s | 1.86× faster |
| pnpm | 3.16s | 1.83× faster |
| npm | 5.77s | baseline |
| yarn (berry) | 9.77s | 1.69× slower |
| yarn | 25s | 4.3× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 523ms | 10.3× faster |
| bun | 524ms | 10.3× faster |
| bnpm | 556ms | 9.7× faster |
| aube | 825ms | 6.6× faster |
| yarn (zpm) | 1.25s | 4.3× faster |
| deno | 1.36s | 4.0× faster |
| pnpm | 1.94s | 2.8× faster |
| upm | 2.02s | 2.7× faster |
| vlt | 2.44s | 2.2× faster |
| npm | 5.41s | baseline |
| yarn (berry) | 5.79s | 1.07× slower |
| yarn | 20.9s | 3.9× slower |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 143ms | 7.6× faster |
| bnpm | 149ms | 7.3× faster |
| bun | 164ms | 6.7× faster |
| aube | 250ms | 4.4× faster |
| deno | 282ms | 3.9× faster |
| yarn (zpm) | 588ms | 1.86× faster |
| vlt | 590ms | 1.86× faster |
| pnpm | 619ms | 1.77× faster |
| upm | 645ms | 1.70× faster |
| npm | 1.09s | baseline |
| yarn (berry) | 2.22s | 2.0× slower |
| yarn | 3.75s | 3.4× slower |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 502ms | 8.1× faster |
| bnpm (global store) | 541ms | 7.6× faster |
| bnpm | 585ms | 7.0× faster |
| aube | 878ms | 4.7× faster |
| yarn (zpm) | 1.23s | 3.3× faster |
| deno | 1.28s | 3.2× faster |
| vlt | 2.02s | 2.0× faster |
| pnpm | 2.22s | 1.84× faster |
| upm | 2.23s | 1.83× faster |
| npm | 4.09s | baseline |
| yarn (berry) | 5.6s | 1.37× slower |
| yarn | 13s | 3.2× slower |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 0.416 | 7.561 | 1.188 | 0.866 | 0.523 | 0.143 | 0.541 |
| bnpm | 0.456 | 8.162 | 1.437 | 0.912 | 0.556 | 0.149 | 0.585 |
| bun | 0.58 | 8.975 | 1.186 | 0.786 | 0.524 | 0.164 | 0.502 |
| aube | 0.824 | 8.982 | 1.86 | 1.242 | 0.825 | 0.25 | 0.878 |
| deno | 0.971 | 9.308 | 3.643 | 2.411 | 1.355 | 0.282 | 1.285 |
| vlt | 1.488 | 9.464 | 5.311 | 2.217 | 2.444 | 0.59 | 2.019 |
| pnpm | 1.302 | 15.654 | 3.346 | 3.157 | 1.938 | 0.619 | 2.219 |
| upm | 1.693 | 15.868 | 5.689 | 3.104 | 2.019 | 0.645 | 2.235 |
| yarn (zpm) | 0.771 | 24.981 | 2.167 | 2.252 | 1.248 | 0.588 | 1.232 |
| npm | 3.232 | 27.484 | 9.382 | 5.773 | 5.405 | 1.094 | 4.089 |
| yarn (berry) | 3.731 | 44.069 | 10.522 | 9.768 | 5.786 | 2.222 | 5.599 |
| yarn | 12.286 | 94.87 | 23.83 | 24.983 | 20.929 | 3.752 | 13.042 |

## Per-package install time

Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.

### Per-package time by tool

Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.

| Tool | Per package | Against npm |
| --- | --- | --- |
| bnpm (global store) | 2.0ms | 6.3× faster |
| bnpm | 2.2ms | 5.8× faster |
| bun | 2.2ms | 5.8× faster |
| aube | 3.1ms | 4.1× faster |
| deno | 4.3ms | 3.0× faster |
| yarn (zpm) | 5.0ms | 2.6× faster |
| vlt | 6.0ms | 2.1× faster |
| pnpm | 6.5ms | 1.96× faster |
| upm | 7.1ms | 1.78× faster |
| npm | 12.7ms | baseline |
| yarn (berry) | 19.5ms | 1.53× slower |
| yarn | 46.1ms | 3.6× slower |

### Per-package time data

Milliseconds per installed package, per fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 1.50 | 4.39 | 0.89 | 2.44 | 1.20 | 2.56 | 1.25 |
| bnpm | 1.65 | 4.74 | 1.07 | 2.57 | 1.27 | 2.66 | 1.35 |
| bun | 2.09 | 5.32 | 0.74 | 2.16 | 1.13 | 2.93 | 1.12 |
| aube | 2.97 | 5.53 | 1.39 | 3.50 | 1.85 | 4.46 | 2.05 |
| deno | 3.47 | 5.97 | 2.72 | 6.72 | 3.04 | 4.95 | 2.99 |
| vlt | 5.37 | 5.92 | 3.95 | 6.24 | 5.55 | 10.34 | 4.70 |
| pnpm | 4.70 | 8.76 | 2.50 | 8.89 | 4.35 | 11.06 | 5.15 |
| upm | 6.11 | 9.68 | 4.21 | 8.74 | 4.62 | 11.52 | 5.16 |
| yarn (zpm) | 2.79 | 8.85 | 1.40 | 6.20 | 2.58 | 10.14 | 2.73 |
| npm | 11.67 | 14.64 | 6.42 | 15.90 | 11.98 | 19.54 | 9.03 |
| yarn (berry) | 13.52 | 23.21 | 7.66 | 26.98 | 12.94 | 39.68 | 12.55 |
| yarn | 44.04 | 51.64 | 17.14 | 68.45 | 46.41 | 65.82 | 28.98 |

## Install footprint

### Package count

Packages each tool installed, counted from the installed tree after the run.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 277 | 1723 | 1341 | 355 | 437 | 56 | 433 |
| bnpm | 277 | 1723 | 1341 | 355 | 437 | 56 | 433 |
| bun | 277 | 1688 | 1595 | 363 | 465 | 56 | 447 |
| aube | 277 | 1624 | 1342 | 355 | 447 | 56 | 429 |
| deno | 280 | 1559 | 1338 | 359 | 446 | 57 | 430 |
| vlt | 277 | 1599 | 1345 | 355 | 440 | 57 | 430 |
| pnpm | 277 | 1788 | 1341 | 355 | 446 | 56 | 431 |
| upm | 277 | 1640 | 1352 | 355 | 437 | 56 | 433 |
| yarn (zpm) | 276 | 2822 | 1552 | 363 | 483 | 58 | 452 |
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

