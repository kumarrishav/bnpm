---
title: "Package managers — vltpkg/benchmarks with bnpm (fixes applied to bnpm only)"
scenario: "add-singleton"
---

1. [vltpkg/benchmarks with bnpm (fixes applied to bnpm only)](README.md)
2. Package managers
3. add-singleton

add-singleton

# `bun` is fastest at 83ms, 9.4× faster than `npm`.

Add one never-before-fetched package with zero dependencies (@vltpkg/xdg) to an installed project: lockfile, node_modules and the project's cache all present.

Mean install time across 7 fixtures, from the run of 2026-12-29 on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

- Run: 2026-12-29, one run (no trend window).
- Measured: mean install time across 7 fixtures, on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 83ms

bun

**Against npm**: 9.4×

faster, on the mean

**Fixtures won**: 7 / 7

where bun was fastest outright

**Spread**: 26.0×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added the way upm is; every result file is in bench/vlt/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bun | bun | 0.083 | 57.9% | 9.4× faster | 7/7 | 1.5.0 |
| 2 | bnpm | bnpm | 0.183 | 12.3% | 4.3× faster | 7/7 | 0.3.1 @ 54244c3 (mixed, see caveats) |
| 3 | deno | deno | 0.335 | 17.5% | 2.3× faster | 7/7 | 2.9.10 |
| 4 | aube | aube | 0.377 | 35.4% | 2.1× faster | 7/7 | 2.14.0 |
| 5 | yarn (zpm) | zpm | 0.549 | 10.1% | 1.42× faster | 7/7 | 6.0.0-rc.25 |
| 6 | vlt | vlt | 0.641 | 7.7% | 1.22× faster | 7/7 | 1.10.1 |
| 7 | upm | upm | 0.742 | 1.9% | 1.05× faster | 7/7 | 1.5.1 |
| 8 | pnpm | pnpm | 0.743 | 37.5% | 1.05× faster | 7/7 | 12.31.0 |
| 9 | npm | npm | 0.781 | 3.0% | baseline | 7/7 | 12.2.3 |
| 10 | yarn (berry) | berry | 1.398 | 2.2% | 1.79× slower | 7/7 | 4.19.0 |
| 11 | yarn | yarn | 2.171 | 1.4% | 2.8× slower | 7/7 | 1.22.22 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 83ms | 9.4× faster |
| bnpm | 183ms | 4.3× faster |
| deno | 335ms | 2.3× faster |
| aube | 377ms | 2.1× faster |
| yarn (zpm) | 549ms | 1.42× faster |
| vlt | 641ms | 1.22× faster |
| upm | 742ms | 1.05× faster |
| pnpm | 743ms | 1.05× faster |
| npm | 781ms | baseline |
| yarn (berry) | 1.4s | 1.79× slower |
| yarn | 2.17s | 2.8× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 61ms | 8.5× faster |
| pnpm | 180ms | 2.9× faster |
| bnpm | 193ms | 2.7× faster |
| deno | 208ms | 2.5× faster |
| aube | 279ms | 1.87× faster |
| yarn (zpm) | 333ms | 1.57× faster |
| upm | 384ms | 1.36× faster |
| vlt | 450ms | 1.16× faster |
| npm | 523ms | baseline |
| yarn (berry) | 770ms | 1.47× slower |
| yarn | 900ms | 1.72× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 106ms | 17.1× faster |
| bnpm | 222ms | 8.2× faster |
| aube | 730ms | 2.5× faster |
| deno | 739ms | 2.4× faster |
| yarn (zpm) | 1.18s | 1.53× faster |
| vlt | 1.21s | 1.50× faster |
| npm | 1.81s | baseline |
| upm | 2.16s | 1.19× slower |
| yarn (berry) | 3.39s | 1.87× slower |
| pnpm | 3.43s | 1.89× slower |
| yarn | 7.76s | 4.3× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 155ms | 6.3× faster |
| bnpm | 183ms | 5.4× faster |
| deno | 304ms | 3.2× faster |
| aube | 503ms | 1.96× faster |
| pnpm | 554ms | 1.78× faster |
| yarn (zpm) | 681ms | 1.45× faster |
| vlt | 917ms | 1.07× faster |
| npm | 985ms | baseline |
| upm | 1.02s | 1.03× slower |
| yarn (berry) | 1.8s | 1.83× slower |
| yarn | 2.59s | 2.6× slower |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 67ms | 7.9× faster |
| bnpm | 183ms | 2.9× faster |
| aube | 265ms | 1.99× faster |
| pnpm | 310ms | 1.71× faster |
| deno | 326ms | 1.62× faster |
| vlt | 444ms | 1.19× faster |
| upm | 499ms | 1.06× faster |
| npm | 529ms | baseline |
| yarn (zpm) | 566ms | 1.07× slower |
| yarn (berry) | 1.09s | 2.1× slower |
| yarn | 1.15s | 2.2× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 79ms | 8.0× faster |
| bnpm | 169ms | 3.7× faster |
| deno | 288ms | 2.2× faster |
| pnpm | 304ms | 2.1× faster |
| aube | 312ms | 2.0× faster |
| yarn (zpm) | 428ms | 1.47× faster |
| upm | 460ms | 1.37× faster |
| vlt | 601ms | 1.05× faster |
| npm | 629ms | baseline |
| yarn (berry) | 1s | 1.59× slower |
| yarn | 1.21s | 1.92× slower |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 57ms | 6.7× faster |
| pnpm | 133ms | 2.9× faster |
| deno | 158ms | 2.4× faster |
| bnpm | 159ms | 2.4× faster |
| upm | 218ms | 1.76× faster |
| yarn (zpm) | 262ms | 1.46× faster |
| aube | 289ms | 1.33× faster |
| vlt | 340ms | 1.13× faster |
| npm | 383ms | baseline |
| yarn | 459ms | 1.20× slower |
| yarn (berry) | 611ms | 1.59× slower |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 59ms | 10.3× faster |
| bnpm | 174ms | 3.5× faster |
| aube | 261ms | 2.3× faster |
| pnpm | 293ms | 2.1× faster |
| deno | 320ms | 1.90× faster |
| yarn (zpm) | 396ms | 1.53× faster |
| upm | 455ms | 1.33× faster |
| vlt | 531ms | 1.14× faster |
| npm | 607ms | baseline |
| yarn (berry) | 1.12s | 1.85× slower |
| yarn | 1.13s | 1.87× slower |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 0.061 | 0.106 | 0.155 | 0.067 | 0.079 | 0.057 | 0.059 |
| bnpm | 0.193 | 0.222 | 0.183 | 0.183 | 0.169 | 0.159 | 0.174 |
| deno | 0.208 | 0.739 | 0.304 | 0.326 | 0.288 | 0.158 | 0.32 |
| aube | 0.279 | 0.73 | 0.503 | 0.265 | 0.312 | 0.289 | 0.261 |
| yarn (zpm) | 0.333 | 1.181 | 0.681 | 0.566 | 0.428 | 0.262 | 0.396 |
| vlt | 0.45 | 1.206 | 0.917 | 0.444 | 0.601 | 0.34 | 0.531 |
| upm | 0.384 | 2.157 | 1.02 | 0.499 | 0.46 | 0.218 | 0.455 |
| pnpm | 0.18 | 3.428 | 0.554 | 0.31 | 0.304 | 0.133 | 0.293 |
| npm | 0.523 | 1.81 | 0.985 | 0.529 | 0.629 | 0.383 | 0.607 |
| yarn (berry) | 0.77 | 3.391 | 1.8 | 1.09 | 1 | 0.611 | 1.123 |
| yarn | 0.9 | 7.763 | 2.589 | 1.148 | 1.208 | 0.459 | 1.131 |

## Per-package install time

Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.

### Per-package time by tool

Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.

| Tool | Per package | Against npm |
| --- | --- | --- |
| bun | 0.3ms | 7.7× faster |
| bnpm | 0.7ms | 2.9× faster |
| deno | 0.9ms | 2.2× faster |
| pnpm | 1.1ms | 1.90× faster |
| aube | 1.3ms | 1.62× faster |
| yarn (zpm) | 1.4ms | 1.47× faster |
| upm | 1.5ms | 1.33× faster |
| vlt | 1.8ms | 1.12× faster |
| npm | 2.0ms | baseline |
| yarn (berry) | 3.4ms | 1.69× slower |
| yarn | 3.6ms | 1.78× slower |

### Per-package time data

Milliseconds per installed package, per fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 0.22 | 0.06 | 0.10 | 0.18 | 0.17 | 0.97 | 0.13 |
| bnpm | 0.70 | 0.14 | 0.14 | 0.51 | 0.39 | 2.69 | 0.40 |
| deno | 0.74 | 0.47 | 0.23 | 0.90 | 0.64 | 2.63 | 0.74 |
| aube | 1.01 | 0.45 | 0.37 | 0.75 | 0.70 | 4.89 | 0.61 |
| yarn (zpm) | 1.20 | 0.42 | 0.44 | 1.55 | 0.88 | 4.29 | 0.87 |
| vlt | 1.62 | 0.75 | 0.68 | 1.25 | 1.37 | 5.77 | 1.23 |
| upm | 1.38 | 1.32 | 0.75 | 1.40 | 1.05 | 3.69 | 1.04 |
| pnpm | 0.65 | 1.92 | 0.41 | 0.87 | 0.68 | 2.25 | 0.68 |
| npm | 1.88 | 0.96 | 0.67 | 1.45 | 1.39 | 6.49 | 1.33 |
| yarn (berry) | 2.78 | 1.79 | 1.31 | 3.00 | 2.23 | 10.35 | 2.52 |
| yarn | 3.21 | 4.23 | 1.86 | 3.14 | 2.67 | 7.66 | 2.51 |

## Install footprint

### Package count

Packages each tool installed, counted from the installed tree after the run.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 278 | 1689 | 1596 | 364 | 466 | 59 | 449 |
| bnpm | 278 | 1628 | 1342 | 356 | 438 | 59 | 436 |
| deno | 281 | 1560 | 1339 | 360 | 449 | 60 | 433 |
| aube | 278 | 1623 | 1343 | 356 | 449 | 59 | 432 |
| yarn (zpm) | 277 | 2818 | 1553 | 364 | 485 | 61 | 454 |
| vlt | 278 | 1600 | 1346 | 356 | 439 | 59 | 433 |
| upm | 278 | 1640 | 1353 | 356 | 439 | 59 | 436 |
| pnpm | 278 | 1788 | 1342 | 356 | 448 | 59 | 434 |
| npm | 278 | 1877 | 1462 | 364 | 452 | 59 | 457 |
| yarn (berry) | 277 | 1898 | 1374 | 363 | 449 | 59 | 446 |
| yarn | 280 | 1836 | 1391 | 366 | 452 | 60 | 450 |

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

