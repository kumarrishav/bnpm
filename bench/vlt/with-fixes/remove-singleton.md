---
title: "Package managers — vltpkg/benchmarks with bnpm (fixes applied to bnpm only)"
scenario: "remove-singleton"
---

1. [vltpkg/benchmarks with bnpm (fixes applied to bnpm only)](README.md)
2. Package managers
3. remove-singleton

remove-singleton

# `bun` is fastest at 15ms, 45.9× faster than `npm`.

Remove that zero-dependency package again from an installed project that has it.

Mean install time across 7 fixtures, from the run of 2026-12-29 on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

- Run: 2026-12-29, one run (no trend window).
- Measured: mean install time across 7 fixtures, on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 15ms

bun

**Against npm**: 45.9×

faster, on the mean

**Fixtures won**: 7 / 7

where bun was fastest outright

**Spread**: 130.5×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added the way upm is; every result file is in bench/vlt/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bun | bun | 0.015 | 4.1% | 45.9× faster | 7/7 | 1.5.0 |
| 2 | bnpm | bnpm | 0.025 | 56.9% | 28.1× faster | 7/7 | 0.3.1 @ 54244c3 (mixed, see caveats) |
| 3 | aube | aube | 0.072 | 4.7% | 9.8× faster | 7/7 | 2.14.0 |
| 4 | deno | deno | 0.207 | 13.0% | 3.4× faster | 7/7 | 2.9.10 |
| 5 | yarn (zpm) | zpm | 0.308 | 12.1% | 2.3× faster | 7/7 | 6.0.0-rc.25 |
| 6 | vlt | vlt | 0.489 | 3.2% | 1.44× faster | 7/7 | 1.10.1 |
| 7 | pnpm | pnpm | 0.517 | 9.1% | 1.36× faster | 7/7 | 12.31.0 |
| 8 | upm | upm | 0.632 | 1.1% | 1.11× faster | 7/7 | 1.5.1 |
| 9 | npm | npm | 0.704 | 2.7% | baseline | 7/7 | 12.2.3 |
| 10 | yarn (berry) | berry | 1.238 | 1.6% | 1.76× slower | 7/7 | 4.19.0 |
| 11 | yarn | yarn | 2.001 | 1.8% | 2.8× slower | 7/7 | 1.22.22 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 15ms | 45.9× faster |
| bnpm | 25ms | 28.1× faster |
| aube | 72ms | 9.8× faster |
| deno | 207ms | 3.4× faster |
| yarn (zpm) | 308ms | 2.3× faster |
| vlt | 489ms | 1.44× faster |
| pnpm | 517ms | 1.36× faster |
| upm | 632ms | 1.11× faster |
| npm | 704ms | baseline |
| yarn (berry) | 1.24s | 1.76× slower |
| yarn | 2s | 2.8× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 8ms | 55.2× faster |
| bnpm | 11ms | 40.7× faster |
| aube | 40ms | 10.6× faster |
| yarn (zpm) | 77ms | 5.6× faster |
| deno | 79ms | 5.4× faster |
| pnpm | 99ms | 4.3× faster |
| upm | 285ms | 1.50× faster |
| vlt | 297ms | 1.44× faster |
| npm | 427ms | baseline |
| yarn (berry) | 607ms | 1.42× slower |
| yarn | 832ms | 1.95× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 44ms | 38.8× faster |
| bnpm | 92ms | 18.6× faster |
| aube | 204ms | 8.4× faster |
| deno | 578ms | 3.0× faster |
| yarn (zpm) | 1s | 1.71× faster |
| vlt | 1.06s | 1.61× faster |
| npm | 1.71s | baseline |
| upm | 2.07s | 1.21× slower |
| pnpm | 2.69s | 1.57× slower |
| yarn (berry) | 3.31s | 1.93× slower |
| yarn | 7.24s | 4.2× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 22ms | 44.8× faster |
| bnpm | 29ms | 34.3× faster |
| aube | 99ms | 10.2× faster |
| deno | 181ms | 5.6× faster |
| pnpm | 267ms | 3.8× faster |
| yarn (zpm) | 355ms | 2.8× faster |
| vlt | 716ms | 1.41× faster |
| upm | 848ms | 1.19× faster |
| npm | 1.01s | baseline |
| yarn (berry) | 1.59s | 1.58× slower |
| yarn | 2.36s | 2.3× slower |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 8ms | 55.9× faster |
| bnpm | 11ms | 40.5× faster |
| aube | 37ms | 12.6× faster |
| pnpm | 140ms | 3.3× faster |
| deno | 248ms | 1.87× faster |
| vlt | 314ms | 1.47× faster |
| yarn (zpm) | 341ms | 1.36× faster |
| upm | 400ms | 1.16× faster |
| npm | 463ms | baseline |
| yarn (berry) | 923ms | 2.00× slower |
| yarn | 1.04s | 2.2× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 10ms | 54.9× faster |
| bnpm | 13ms | 41.8× faster |
| aube | 52ms | 10.8× faster |
| deno | 128ms | 4.4× faster |
| yarn (zpm) | 132ms | 4.2× faster |
| pnpm | 254ms | 2.2× faster |
| upm | 360ms | 1.54× faster |
| vlt | 454ms | 1.22× faster |
| npm | 555ms | baseline |
| yarn (berry) | 809ms | 1.46× slower |
| yarn | 1.1s | 1.99× slower |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 4ms | 62.5× faster |
| bnpm | 6ms | 50.7× faster |
| aube | 23ms | 12.0× faster |
| deno | 47ms | 6.0× faster |
| pnpm | 52ms | 5.4× faster |
| yarn (zpm) | 83ms | 3.4× faster |
| upm | 115ms | 2.4× faster |
| vlt | 190ms | 1.48× faster |
| npm | 281ms | baseline |
| yarn | 367ms | 1.31× slower |
| yarn (berry) | 474ms | 1.69× slower |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 10ms | 47.4× faster |
| bnpm | 13ms | 35.8× faster |
| aube | 50ms | 9.6× faster |
| pnpm | 117ms | 4.1× faster |
| yarn (zpm) | 168ms | 2.9× faster |
| deno | 188ms | 2.5× faster |
| upm | 353ms | 1.36× faster |
| vlt | 392ms | 1.22× faster |
| npm | 480ms | baseline |
| yarn (berry) | 960ms | 2.00× slower |
| yarn | 1.06s | 2.2× slower |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 0.008 | 0.044 | 0.022 | 0.008 | 0.01 | 0.004 | 0.01 |
| bnpm | 0.011 | 0.092 | 0.029 | 0.011 | 0.013 | 0.006 | 0.013 |
| aube | 0.04 | 0.204 | 0.099 | 0.037 | 0.052 | 0.023 | 0.05 |
| deno | 0.079 | 0.578 | 0.181 | 0.248 | 0.128 | 0.047 | 0.188 |
| yarn (zpm) | 0.077 | 1.002 | 0.355 | 0.341 | 0.132 | 0.083 | 0.168 |
| vlt | 0.297 | 1.062 | 0.716 | 0.314 | 0.454 | 0.19 | 0.392 |
| pnpm | 0.099 | 2.691 | 0.267 | 0.14 | 0.254 | 0.052 | 0.117 |
| upm | 0.285 | 2.066 | 0.848 | 0.4 | 0.36 | 0.115 | 0.353 |
| npm | 0.427 | 1.712 | 1.008 | 0.463 | 0.555 | 0.281 | 0.48 |
| yarn (berry) | 0.607 | 3.306 | 1.588 | 0.923 | 0.809 | 0.474 | 0.96 |
| yarn | 0.832 | 7.242 | 2.362 | 1.041 | 1.102 | 0.367 | 1.058 |

## Per-package install time

Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.

### Per-package time by tool

Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.

| Tool | Per package | Against npm |
| --- | --- | --- |
| bun | 0.0ms | 54.3× faster |
| bnpm | 0.0ms | 37.8× faster |
| aube | 0.2ms | 10.7× faster |
| deno | 0.4ms | 3.9× faster |
| yarn (zpm) | 0.5ms | 3.0× faster |
| pnpm | 0.6ms | 2.8× faster |
| upm | 1.1ms | 1.51× faster |
| vlt | 1.2ms | 1.38× faster |
| npm | 1.6ms | baseline |
| yarn (berry) | 2.8ms | 1.71× slower |
| yarn | 3.2ms | 1.95× slower |

### Per-package time data

Milliseconds per installed package, per fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 0.03 | 0.03 | 0.01 | 0.02 | 0.02 | 0.08 | 0.02 |
| bnpm | 0.04 | 0.06 | 0.02 | 0.03 | 0.03 | 0.10 | 0.03 |
| aube | 0.14 | 0.13 | 0.07 | 0.10 | 0.12 | 0.40 | 0.12 |
| deno | 0.28 | 0.37 | 0.13 | 0.69 | 0.29 | 0.79 | 0.44 |
| yarn (zpm) | 0.28 | 0.36 | 0.23 | 0.94 | 0.27 | 1.38 | 0.37 |
| vlt | 1.07 | 0.66 | 0.53 | 0.88 | 1.04 | 3.28 | 0.91 |
| pnpm | 0.36 | 1.51 | 0.20 | 0.39 | 0.57 | 0.89 | 0.27 |
| upm | 1.03 | 1.26 | 0.63 | 1.13 | 0.82 | 1.98 | 0.81 |
| npm | 1.54 | 0.91 | 0.69 | 1.27 | 1.23 | 4.84 | 1.05 |
| yarn (berry) | 2.20 | 1.74 | 1.16 | 2.55 | 1.81 | 8.16 | 2.16 |
| yarn | 2.98 | 3.95 | 1.70 | 2.85 | 2.44 | 6.22 | 2.36 |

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
| pnpm | 277 | 1787 | 1341 | 355 | 447 | 58 | 433 |
| upm | 277 | 1639 | 1352 | 355 | 438 | 58 | 435 |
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

