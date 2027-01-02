---
title: "Package managers — vltpkg/benchmarks with bnpm 0.4.4"
scenario: "add-singleton"
---

1. [vltpkg/benchmarks with bnpm 0.4.4](README.md)
2. Package managers
3. add-singleton

add-singleton

# `bun` is fastest at 63ms, 12.7× faster than `npm`.

Add one never-before-fetched package with zero dependencies (@vltpkg/xdg) to an installed project: lockfile, node_modules and the project's cache all present.

Mean install time across 7 fixtures, from the run of 2027-01-02 (run 5) on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

- Run: 2027-01-02 (run 5), one run (no trend window).
- Measured: mean install time across 7 fixtures, on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 63ms

bun

**Against npm**: 12.7×

faster, on the mean

**Fixtures won**: 6 / 7

where bun was fastest outright

**Spread**: 35.3×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added twice: its default layout (bnpm) and its opt-in global store (bnpm (global store), the same binary with --global-store); every result file is in bench/vlt/run5/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bun | bun | 0.063 | 35.9% | 12.7× faster | 7/7 | 1.5.0 |
| 2 | bnpm | bnpm | 0.077 | 22.5% | 10.4× faster | 7/7 | 0.4.4 (Blood 0.0.30) |
| 3 | bnpm (global store) | bnpmgvs | 0.092 | 24.4% | 8.7× faster | 7/7 | 0.4.4, --global-store |
| 4 | deno | deno | 0.366 | 53.3% | 2.2× faster | 7/7 | 2.9.10 |
| 5 | aube | aube | 0.475 | 179.3% | 1.68× faster | 7/7 | 2.14.0 |
| 6 | vlt | vlt | 0.64 | 7.1% | 1.25× faster | 7/7 | 1.10.1 |
| 7 | pnpm | pnpm | 0.667 | 13.3% | 1.20× faster | 7/7 | 12.31.0 |
| 8 | upm | upm | 0.755 | 3.3% | 1.06× faster | 7/7 | 1.5.1 |
| 9 | npm | npm | 0.797 | 3.5% | baseline | 7/7 | 12.2.3 |
| 10 | yarn (zpm) | zpm | 1.003 | 94.1% | 1.26× slower | 7/7 | 6.0.0-rc.20 |
| 11 | yarn (berry) | berry | 1.416 | 1.4% | 1.78× slower | 7/7 | 4.19.0 |
| 12 | yarn | yarn | 2.21 | 2.5% | 2.8× slower | 7/7 | 1.22.22 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 63ms | 12.7× faster |
| bnpm | 77ms | 10.4× faster |
| bnpm (global store) | 92ms | 8.7× faster |
| deno | 366ms | 2.2× faster |
| aube | 475ms | 1.68× faster |
| vlt | 640ms | 1.25× faster |
| pnpm | 667ms | 1.20× faster |
| upm | 755ms | 1.06× faster |
| npm | 797ms | baseline |
| yarn (zpm) | 1s | 1.26× slower |
| yarn (berry) | 1.42s | 1.78× slower |
| yarn | 2.21s | 2.8× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 49ms | 10.5× faster |
| bnpm | 57ms | 8.9× faster |
| bnpm (global store) | 59ms | 8.7× faster |
| pnpm | 177ms | 2.9× faster |
| deno | 247ms | 2.1× faster |
| aube | 259ms | 1.98× faster |
| yarn (zpm) | 309ms | 1.66× faster |
| upm | 383ms | 1.34× faster |
| vlt | 436ms | 1.18× faster |
| npm | 513ms | baseline |
| yarn (berry) | 748ms | 1.46× slower |
| yarn | 904ms | 1.76× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 90ms | 19.4× faster |
| bnpm | 135ms | 12.9× faster |
| bnpm (global store) | 229ms | 7.6× faster |
| aube | 705ms | 2.5× faster |
| deno | 956ms | 1.82× faster |
| vlt | 1.24s | 1.41× faster |
| npm | 1.74s | baseline |
| upm | 2.24s | 1.29× slower |
| pnpm | 2.89s | 1.66× slower |
| yarn (berry) | 3.51s | 2.0× slower |
| yarn (zpm) | 4.3s | 2.5× slower |
| yarn | 7.95s | 4.6× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 69ms | 17.3× faster |
| bnpm | 81ms | 14.7× faster |
| bnpm (global store) | 89ms | 13.3× faster |
| deno | 292ms | 4.1× faster |
| aube | 314ms | 3.8× faster |
| pnpm | 592ms | 2.0× faster |
| yarn (zpm) | 596ms | 1.99× faster |
| vlt | 891ms | 1.33× faster |
| upm | 1.02s | 1.17× faster |
| npm | 1.19s | baseline |
| yarn (berry) | 1.8s | 1.51× slower |
| yarn | 2.63s | 2.2× slower |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 59ms | 9.5× faster |
| bnpm | 63ms | 9.0× faster |
| bun | 75ms | 7.5× faster |
| aube | 211ms | 2.7× faster |
| pnpm | 324ms | 1.74× faster |
| deno | 330ms | 1.71× faster |
| vlt | 460ms | 1.22× faster |
| upm | 523ms | 1.08× faster |
| npm | 562ms | baseline |
| yarn (zpm) | 735ms | 1.31× slower |
| yarn (berry) | 1.16s | 2.1× slower |
| yarn | 1.21s | 2.1× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 54ms | 11.1× faster |
| bnpm (global store) | 76ms | 7.9× faster |
| bnpm | 84ms | 7.2× faster |
| deno | 250ms | 2.4× faster |
| pnpm | 292ms | 2.1× faster |
| aube | 355ms | 1.70× faster |
| yarn (zpm) | 396ms | 1.52× faster |
| upm | 444ms | 1.36× faster |
| vlt | 546ms | 1.10× faster |
| npm | 603ms | baseline |
| yarn (berry) | 921ms | 1.53× slower |
| yarn | 1.13s | 1.88× slower |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 46ms | 7.9× faster |
| bnpm (global store) | 52ms | 7.0× faster |
| bnpm | 57ms | 6.4× faster |
| pnpm | 114ms | 3.2× faster |
| deno | 140ms | 2.6× faster |
| upm | 199ms | 1.84× faster |
| yarn (zpm) | 271ms | 1.35× faster |
| vlt | 341ms | 1.07× faster |
| npm | 366ms | baseline |
| yarn | 431ms | 1.18× slower |
| yarn (berry) | 603ms | 1.65× slower |
| aube | 1.2s | 3.3× slower |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 54ms | 11.1× faster |
| bnpm | 61ms | 9.9× faster |
| bnpm (global store) | 80ms | 7.6× faster |
| pnpm | 275ms | 2.2× faster |
| aube | 284ms | 2.1× faster |
| deno | 344ms | 1.76× faster |
| yarn (zpm) | 414ms | 1.46× faster |
| upm | 482ms | 1.26× faster |
| vlt | 568ms | 1.07× faster |
| npm | 606ms | baseline |
| yarn (berry) | 1.18s | 1.94× slower |
| yarn | 1.21s | 2.0× slower |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 0.049 | 0.09 | 0.069 | 0.075 | 0.054 | 0.046 | 0.054 |
| bnpm | 0.057 | 0.135 | 0.081 | 0.063 | 0.084 | 0.057 | 0.061 |
| bnpm (global store) | 0.059 | 0.229 | 0.089 | 0.059 | 0.076 | 0.052 | 0.08 |
| deno | 0.247 | 0.956 | 0.292 | 0.33 | 0.25 | 0.14 | 0.344 |
| aube | 0.259 | 0.705 | 0.314 | 0.211 | 0.355 | 1.197 | 0.284 |
| vlt | 0.436 | 1.236 | 0.891 | 0.46 | 0.546 | 0.341 | 0.568 |
| pnpm | 0.177 | 2.894 | 0.592 | 0.324 | 0.292 | 0.114 | 0.275 |
| upm | 0.383 | 2.239 | 1.016 | 0.523 | 0.444 | 0.199 | 0.482 |
| npm | 0.513 | 1.743 | 1.187 | 0.562 | 0.603 | 0.366 | 0.606 |
| yarn (zpm) | 0.309 | 4.302 | 0.596 | 0.735 | 0.396 | 0.271 | 0.414 |
| yarn (berry) | 0.748 | 3.509 | 1.796 | 1.159 | 0.921 | 0.603 | 1.176 |
| yarn | 0.904 | 7.95 | 2.632 | 1.206 | 1.131 | 0.431 | 1.214 |

## Per-package install time

Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.

### Per-package time by tool

Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.

| Tool | Per package | Against npm |
| --- | --- | --- |
| bun | 0.2ms | 9.3× faster |
| bnpm (global store) | 0.3ms | 7.7× faster |
| bnpm | 0.3ms | 7.7× faster |
| deno | 0.9ms | 2.2× faster |
| pnpm | 1.0ms | 2.1× faster |
| upm | 1.5ms | 1.34× faster |
| yarn (zpm) | 1.6ms | 1.25× faster |
| vlt | 1.8ms | 1.11× faster |
| npm | 2.0ms | baseline |
| yarn (berry) | 3.5ms | 1.71× slower |
| aube | 3.5ms | 1.73× slower |
| yarn | 3.6ms | 1.78× slower |

### Per-package time data

Milliseconds per installed package, per fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 0.18 | 0.05 | 0.04 | 0.21 | 0.12 | 0.81 | 0.12 |
| bnpm | 0.21 | 0.08 | 0.06 | 0.18 | 0.19 | 1.00 | 0.14 |
| bnpm (global store) | 0.21 | 0.13 | 0.07 | 0.17 | 0.17 | 0.91 | 0.18 |
| deno | 0.88 | 0.61 | 0.22 | 0.92 | 0.56 | 2.41 | 0.80 |
| aube | 0.93 | 0.43 | 0.23 | 0.59 | 0.79 | 21.00 | 0.66 |
| vlt | 1.57 | 0.77 | 0.66 | 1.29 | 1.24 | 5.98 | 1.32 |
| pnpm | 0.64 | 1.62 | 0.44 | 0.91 | 0.65 | 2.00 | 0.64 |
| upm | 1.38 | 1.36 | 0.75 | 1.47 | 1.01 | 3.49 | 1.11 |
| npm | 1.84 | 0.93 | 0.81 | 1.55 | 1.33 | 6.42 | 1.34 |
| yarn (zpm) | 1.11 | 1.52 | 0.38 | 2.02 | 0.82 | 4.59 | 0.91 |
| yarn (berry) | 2.70 | 1.85 | 1.31 | 3.19 | 2.05 | 10.58 | 2.63 |
| yarn | 3.23 | 4.33 | 1.89 | 3.30 | 2.50 | 7.43 | 2.69 |

## Install footprint

### Package count

Packages each tool installed, counted from the installed tree after the run.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 278 | 1689 | 1596 | 364 | 466 | 57 | 448 |
| bnpm | 278 | 1724 | 1342 | 356 | 438 | 57 | 434 |
| bnpm (global store) | 278 | 1724 | 1342 | 356 | 438 | 57 | 434 |
| deno | 281 | 1560 | 1339 | 360 | 448 | 58 | 431 |
| aube | 278 | 1623 | 1343 | 356 | 448 | 57 | 430 |
| vlt | 278 | 1600 | 1346 | 356 | 439 | 57 | 431 |
| pnpm | 278 | 1789 | 1342 | 356 | 447 | 57 | 432 |
| upm | 278 | 1641 | 1353 | 356 | 438 | 57 | 434 |
| npm | 278 | 1878 | 1462 | 364 | 452 | 57 | 454 |
| yarn (zpm) | 277 | 2823 | 1553 | 364 | 484 | 59 | 453 |
| yarn (berry) | 277 | 1900 | 1374 | 363 | 448 | 57 | 447 |
| yarn | 280 | 1838 | 1391 | 366 | 452 | 58 | 451 |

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

