---
title: "Package managers — vltpkg/benchmarks with bnpm (fixes applied to bnpm only)"
scenario: "cache+lockfile"
---

1. [vltpkg/benchmarks with bnpm (fixes applied to bnpm only)](README.md)
2. Package managers
3. cache+lockfile

cache+lockfile

# `aube` is fastest at 92ms, 69.5× faster than `npm`.

Cache and lockfile both warm. No node_modules to reuse.

Mean install time across 7 fixtures, from the run of 2026-12-29 on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

- Run: 2026-12-29, one run (no trend window).
- Measured: mean install time across 7 fixtures, on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 92ms

aube

**Against npm**: 69.5×

faster, on the mean

**Fixtures won**: 5 / 7

where aube was fastest outright

**Spread**: 132.7×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added the way upm is; every result file is in bench/vlt/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | aube | aube | 0.092 | 29.1% | 69.5× faster | 7/7 | 2.14.0 |
| 2 | bnpm | bnpm | 0.632 | 39.2% | 10.1× faster | 7/7 | 0.3.1 @ 54244c3 (mixed, see caveats) |
| 3 | bun | bun | 0.769 | 48.4% | 8.3× faster | 7/7 | 1.5.0 |
| 4 | deno | deno | 0.831 | 36.2% | 7.7× faster | 7/7 | 2.9.10 |
| 5 | upm | upm | 0.844 | 1.7% | 7.5× faster | 7/7 | 1.5.1 |
| 6 | vlt | vlt | 0.975 | 8.3% | 6.5× faster | 7/7 | 1.10.1 |
| 7 | pnpm | pnpm | 1.08 | 34.3% | 5.9× faster | 7/7 | 12.31.0 |
| 8 | yarn (zpm) | zpm | 2.59 | 2.7% | 2.5× faster | 7/7 | 6.0.0-rc.25 |
| 9 | yarn (berry) | berry | 4.671 | 1.5% | 1.36× faster | 7/7 | 4.19.0 |
| 10 | npm | npm | 6.364 | 2.5% | baseline | 7/7 | 12.2.3 |
| 11 | yarn | yarn | 12.153 | 5.7% | 1.91× slower | 7/7 | 1.22.22 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| aube | 92ms | 69.5× faster |
| bnpm | 632ms | 10.1× faster |
| bun | 769ms | 8.3× faster |
| deno | 831ms | 7.7× faster |
| upm | 844ms | 7.5× faster |
| vlt | 975ms | 6.5× faster |
| pnpm | 1.08s | 5.9× faster |
| yarn (zpm) | 2.59s | 2.5× faster |
| yarn (berry) | 4.67s | 1.36× faster |
| npm | 6.36s | baseline |
| yarn | 12.2s | 1.91× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| aube | 41ms | 50.6× faster |
| bun | 56ms | 37.2× faster |
| bnpm | 65ms | 31.8× faster |
| deno | 106ms | 19.5× faster |
| pnpm | 178ms | 11.6× faster |
| yarn (zpm) | 225ms | 9.2× faster |
| upm | 228ms | 9.1× faster |
| vlt | 331ms | 6.3× faster |
| yarn (berry) | 1.51s | 1.37× faster |
| npm | 2.07s | baseline |
| yarn | 2.95s | 1.43× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| aube | 204ms | 127.8× faster |
| bnpm | 3.74s | 7.0× faster |
| upm | 3.89s | 6.7× faster |
| vlt | 4.1s | 6.3× faster |
| deno | 4.79s | 5.4× faster |
| bun | 4.8s | 5.4× faster |
| pnpm | 5.8s | 4.5× faster |
| yarn (zpm) | 15.7s | 1.66× faster |
| yarn (berry) | 18.4s | 1.42× faster |
| npm | 26s | baseline |
| yarn | 51.5s | 1.98× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| aube | 131ms | 47.0× faster |
| bun | 287ms | 21.5× faster |
| bnpm | 343ms | 18.0× faster |
| deno | 449ms | 13.7× faster |
| upm | 795ms | 7.8× faster |
| pnpm | 802ms | 7.7× faster |
| yarn (zpm) | 848ms | 7.3× faster |
| vlt | 1.01s | 6.1× faster |
| yarn (berry) | 4.6s | 1.34× faster |
| npm | 6.17s | baseline |
| yarn | 15.1s | 2.5× slower |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 91ms | 47.3× faster |
| bnpm | 106ms | 40.8× faster |
| aube | 150ms | 28.9× faster |
| deno | 189ms | 22.9× faster |
| pnpm | 255ms | 17.0× faster |
| upm | 311ms | 13.9× faster |
| vlt | 394ms | 11.0× faster |
| yarn (zpm) | 522ms | 8.3× faster |
| yarn (berry) | 3.14s | 1.38× faster |
| npm | 4.33s | baseline |
| yarn | 7.2s | 1.66× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| aube | 43ms | 61.7× faster |
| bun | 67ms | 39.3× faster |
| bnpm | 75ms | 35.1× faster |
| deno | 132ms | 19.9× faster |
| pnpm | 240ms | 11.0× faster |
| upm | 299ms | 8.8× faster |
| yarn (zpm) | 328ms | 8.0× faster |
| vlt | 420ms | 6.3× faster |
| yarn (berry) | 2.07s | 1.27× faster |
| npm | 2.64s | baseline |
| yarn | 3.91s | 1.48× slower |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 13ms | 60.4× faster |
| bnpm | 15ms | 51.5× faster |
| aube | 21ms | 36.1× faster |
| deno | 29ms | 26.2× faster |
| pnpm | 61ms | 12.4× faster |
| upm | 94ms | 8.1× faster |
| yarn (zpm) | 152ms | 5.0× faster |
| vlt | 175ms | 4.3× faster |
| yarn | 583ms | 1.30× faster |
| npm | 759ms | baseline |
| yarn (berry) | 813ms | 1.07× slower |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| aube | 52ms | 49.5× faster |
| bun | 66ms | 38.6× faster |
| bnpm | 77ms | 33.3× faster |
| deno | 127ms | 20.1× faster |
| pnpm | 218ms | 11.7× faster |
| upm | 287ms | 8.9× faster |
| yarn (zpm) | 364ms | 7.0× faster |
| vlt | 388ms | 6.6× faster |
| yarn (berry) | 2.21s | 1.16× faster |
| npm | 2.55s | baseline |
| yarn | 3.78s | 1.48× slower |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| aube | 0.041 | 0.204 | 0.131 | 0.15 | 0.043 | 0.021 | 0.052 |
| bnpm | 0.065 | 3.743 | 0.343 | 0.106 | 0.075 | 0.015 | 0.077 |
| bun | 0.056 | 4.801 | 0.287 | 0.091 | 0.067 | 0.013 | 0.066 |
| deno | 0.106 | 4.788 | 0.449 | 0.189 | 0.132 | 0.029 | 0.127 |
| upm | 0.228 | 3.892 | 0.795 | 0.311 | 0.299 | 0.094 | 0.287 |
| vlt | 0.331 | 4.104 | 1.015 | 0.394 | 0.42 | 0.175 | 0.388 |
| pnpm | 0.178 | 5.803 | 0.802 | 0.255 | 0.24 | 0.061 | 0.218 |
| yarn (zpm) | 0.225 | 15.696 | 0.848 | 0.522 | 0.328 | 0.152 | 0.364 |
| yarn (berry) | 1.51 | 18.362 | 4.596 | 3.141 | 2.071 | 0.813 | 2.207 |
| npm | 2.068 | 26.029 | 6.166 | 4.33 | 2.639 | 0.759 | 2.554 |
| yarn | 2.953 | 51.537 | 15.118 | 7.202 | 3.906 | 0.583 | 3.776 |

## Per-package install time

Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.

### Per-package time by tool

Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.

| Tool | Per package | Against npm |
| --- | --- | --- |
| aube | 0.2ms | 45.3× faster |
| bnpm | 0.5ms | 16.8× faster |
| bun | 0.6ms | 15.6× faster |
| deno | 0.8ms | 11.5× faster |
| pnpm | 1.0ms | 8.5× faster |
| upm | 1.1ms | 8.1× faster |
| vlt | 1.5ms | 5.9× faster |
| yarn (zpm) | 1.8ms | 5.0× faster |
| yarn (berry) | 7.3ms | 1.22× faster |
| npm | 8.9ms | baseline |
| yarn | 13.7ms | 1.55× slower |

### Per-package time data

Milliseconds per installed package, per fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| aube | 0.15 | 0.13 | 0.10 | 0.42 | 0.10 | 0.36 | 0.12 |
| bnpm | 0.23 | 2.30 | 0.26 | 0.30 | 0.17 | 0.25 | 0.18 |
| bun | 0.20 | 2.84 | 0.18 | 0.25 | 0.14 | 0.22 | 0.15 |
| deno | 0.38 | 3.07 | 0.34 | 0.53 | 0.30 | 0.49 | 0.29 |
| upm | 0.82 | 2.37 | 0.59 | 0.88 | 0.68 | 1.63 | 0.66 |
| vlt | 1.19 | 2.57 | 0.75 | 1.11 | 0.95 | 2.97 | 0.90 |
| pnpm | 0.64 | 3.25 | 0.60 | 0.72 | 0.54 | 1.06 | 0.50 |
| yarn (zpm) | 0.81 | 5.57 | 0.55 | 1.44 | 0.68 | 2.53 | 0.80 |
| yarn (berry) | 5.47 | 9.68 | 3.35 | 8.68 | 4.62 | 14.02 | 4.96 |
| npm | 7.47 | 13.87 | 4.22 | 11.93 | 5.85 | 13.09 | 5.60 |
| yarn | 10.58 | 28.09 | 10.88 | 19.73 | 8.66 | 9.88 | 8.41 |

## Install footprint

### Package count

Packages each tool installed, counted from the installed tree after the run.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| aube | 277 | 1624 | 1342 | 355 | 448 | 58 | 431 |
| bnpm | 277 | 1627 | 1341 | 355 | 437 | 58 | 435 |
| bun | 277 | 1688 | 1595 | 363 | 465 | 58 | 448 |
| deno | 280 | 1559 | 1338 | 359 | 447 | 59 | 432 |
| upm | 277 | 1639 | 1352 | 355 | 438 | 58 | 435 |
| vlt | 277 | 1599 | 1345 | 355 | 440 | 59 | 432 |
| pnpm | 277 | 1787 | 1341 | 355 | 447 | 58 | 433 |
| yarn (zpm) | 276 | 2817 | 1552 | 363 | 484 | 60 | 453 |
| yarn (berry) | 276 | 1897 | 1373 | 362 | 448 | 58 | 445 |
| npm | 277 | 1876 | 1461 | 363 | 451 | 58 | 456 |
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

