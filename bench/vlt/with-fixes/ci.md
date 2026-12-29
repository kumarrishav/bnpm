---
title: "Package managers — vltpkg/benchmarks with bnpm (fixes applied to bnpm only)"
scenario: "ci"
---

1. [vltpkg/benchmarks with bnpm (fixes applied to bnpm only)](README.md)
2. Package managers
3. ci

ci

# `aube` is fastest at 83ms, 80.1× faster than `npm`.

The tool's CI-oriented install — npm ci and its equivalents. Requires a lockfile and installs strictly from it.

Mean install time across 7 fixtures, from the run of 2026-12-29 on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

- Run: 2026-12-29, one run (no trend window).
- Measured: mean install time across 7 fixtures, on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 83ms

aube

**Against npm**: 80.1×

faster, on the mean

**Fixtures won**: 5 / 7

where aube was fastest outright

**Spread**: 146.9×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added the way upm is; every result file is in bench/vlt/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | aube | aube | 0.083 | 2.4% | 80.1× faster | 7/7 | 2.14.0 |
| 2 | bnpm | bnpm | 0.728 | 5.9% | 9.1× faster | 7/7 | 0.3.1 @ 54244c3 (mixed, see caveats) |
| 3 | bun | bun | 0.729 | 33.1% | 9.1× faster | 7/7 | 1.5.0 |
| 4 | upm | upm | 0.884 | 14.8% | 7.5× faster | 7/7 | 1.5.1 |
| 5 | deno | deno | 0.913 | 1.4% | 7.2× faster | 7/7 | 2.9.10 |
| 6 | pnpm | pnpm | 0.943 | 11.1% | 7.0× faster | 7/7 | 12.31.0 |
| 7 | vlt | vlt | 0.961 | 11.6% | 6.9× faster | 7/7 | 1.10.1 |
| 8 | yarn (zpm) | zpm | 2.576 | 2.5% | 2.6× faster | 7/7 | 6.0.0-rc.25 |
| 9 | yarn (berry) | berry | 4.743 | 5.3% | 1.39× faster | 7/7 | 4.19.0 |
| 10 | npm | npm | 6.611 | 10.4% | baseline | 7/7 | 12.2.3 |
| 11 | yarn | yarn | 12.134 | 6.1% | 1.84× slower | 7/7 | 1.22.22 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| aube | 83ms | 80.1× faster |
| bnpm | 728ms | 9.1× faster |
| bun | 729ms | 9.1× faster |
| upm | 884ms | 7.5× faster |
| deno | 913ms | 7.2× faster |
| pnpm | 943ms | 7.0× faster |
| vlt | 961ms | 6.9× faster |
| yarn (zpm) | 2.58s | 2.6× faster |
| yarn (berry) | 4.74s | 1.39× faster |
| npm | 6.61s | baseline |
| yarn | 12.1s | 1.84× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| aube | 41ms | 50.4× faster |
| bun | 56ms | 36.7× faster |
| bnpm | 64ms | 32.1× faster |
| deno | 101ms | 20.3× faster |
| pnpm | 178ms | 11.6× faster |
| yarn (zpm) | 223ms | 9.2× faster |
| upm | 235ms | 8.8× faster |
| vlt | 329ms | 6.3× faster |
| yarn (berry) | 1.48s | 1.39× faster |
| npm | 2.06s | baseline |
| yarn | 2.96s | 1.44× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| aube | 184ms | 148.8× faster |
| vlt | 4.08s | 6.7× faster |
| upm | 4.18s | 6.6× faster |
| bnpm | 4.43s | 6.2× faster |
| bun | 4.53s | 6.1× faster |
| pnpm | 4.91s | 5.6× faster |
| deno | 5.38s | 5.1× faster |
| yarn (zpm) | 15.6s | 1.76× faster |
| yarn (berry) | 18.8s | 1.46× faster |
| npm | 27.4s | baseline |
| yarn | 52.7s | 1.92× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| aube | 91ms | 72.4× faster |
| bun | 275ms | 23.9× faster |
| bnpm | 324ms | 20.3× faster |
| deno | 445ms | 14.8× faster |
| pnpm | 749ms | 8.8× faster |
| upm | 779ms | 8.4× faster |
| yarn (zpm) | 852ms | 7.7× faster |
| vlt | 901ms | 7.3× faster |
| yarn (berry) | 4.69s | 1.40× faster |
| npm | 6.58s | baseline |
| yarn | 13.7s | 2.1× slower |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 92ms | 47.0× faster |
| bnpm | 107ms | 40.7× faster |
| aube | 152ms | 28.5× faster |
| deno | 171ms | 25.3× faster |
| pnpm | 254ms | 17.1× faster |
| upm | 320ms | 13.6× faster |
| vlt | 400ms | 10.9× faster |
| yarn (zpm) | 527ms | 8.2× faster |
| yarn (berry) | 3.18s | 1.37× faster |
| npm | 4.34s | baseline |
| yarn | 7.06s | 1.63× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| aube | 40ms | 66.1× faster |
| bun | 68ms | 38.5× faster |
| bnpm | 77ms | 33.9× faster |
| deno | 134ms | 19.5× faster |
| pnpm | 236ms | 11.1× faster |
| upm | 289ms | 9.1× faster |
| yarn (zpm) | 308ms | 8.5× faster |
| vlt | 423ms | 6.2× faster |
| yarn (berry) | 2.02s | 1.30× faster |
| npm | 2.62s | baseline |
| yarn | 3.74s | 1.42× slower |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 12ms | 61.1× faster |
| bnpm | 15ms | 51.5× faster |
| aube | 21ms | 35.5× faster |
| deno | 29ms | 26.5× faster |
| pnpm | 61ms | 12.5× faster |
| upm | 94ms | 8.1× faster |
| yarn (zpm) | 154ms | 4.9× faster |
| vlt | 175ms | 4.3× faster |
| npm | 760ms | baseline |
| yarn (berry) | 837ms | 1.10× slower |
| yarn | 1.07s | 1.41× slower |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| aube | 48ms | 51.0× faster |
| bun | 73ms | 34.0× faster |
| bnpm | 77ms | 32.0× faster |
| deno | 130ms | 19.0× faster |
| pnpm | 219ms | 11.3× faster |
| upm | 290ms | 8.5× faster |
| yarn (zpm) | 361ms | 6.9× faster |
| vlt | 413ms | 6.0× faster |
| yarn (berry) | 2.2s | 1.12× faster |
| npm | 2.47s | baseline |
| yarn | 3.73s | 1.51× slower |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| aube | 0.041 | 0.184 | 0.091 | 0.152 | 0.04 | 0.021 | 0.048 |
| bnpm | 0.064 | 4.434 | 0.324 | 0.107 | 0.077 | 0.015 | 0.077 |
| bun | 0.056 | 4.529 | 0.275 | 0.092 | 0.068 | 0.012 | 0.073 |
| upm | 0.235 | 4.18 | 0.779 | 0.32 | 0.289 | 0.094 | 0.29 |
| deno | 0.101 | 5.377 | 0.445 | 0.171 | 0.134 | 0.029 | 0.13 |
| pnpm | 0.178 | 4.906 | 0.749 | 0.254 | 0.236 | 0.061 | 0.219 |
| vlt | 0.329 | 4.084 | 0.901 | 0.4 | 0.423 | 0.175 | 0.413 |
| yarn (zpm) | 0.223 | 15.606 | 0.852 | 0.527 | 0.308 | 0.154 | 0.361 |
| yarn (berry) | 1.48 | 18.796 | 4.693 | 3.178 | 2.022 | 0.837 | 2.198 |
| npm | 2.062 | 27.436 | 6.58 | 4.344 | 2.625 | 0.76 | 2.473 |
| yarn | 2.961 | 52.723 | 13.656 | 7.064 | 3.737 | 1.069 | 3.725 |

## Per-package install time

Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.

### Per-package time by tool

Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.

| Tool | Per package | Against npm |
| --- | --- | --- |
| aube | 0.2ms | 47.3× faster |
| bun | 0.5ms | 16.4× faster |
| bnpm | 0.6ms | 15.3× faster |
| deno | 0.8ms | 11.0× faster |
| pnpm | 1.0ms | 9.3× faster |
| upm | 1.1ms | 8.0× faster |
| vlt | 1.5ms | 6.0× faster |
| yarn (zpm) | 1.8ms | 5.1× faster |
| yarn (berry) | 7.3ms | 1.22× faster |
| npm | 9.0ms | baseline |
| yarn | 14.7ms | 1.64× slower |

### Per-package time data

Milliseconds per installed package, per fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| aube | 0.15 | 0.11 | 0.07 | 0.43 | 0.09 | 0.37 | 0.11 |
| bnpm | 0.23 | 2.73 | 0.24 | 0.30 | 0.18 | 0.25 | 0.18 |
| bun | 0.20 | 2.68 | 0.17 | 0.25 | 0.15 | 0.21 | 0.16 |
| upm | 0.85 | 2.55 | 0.58 | 0.90 | 0.66 | 1.62 | 0.67 |
| deno | 0.36 | 3.45 | 0.33 | 0.48 | 0.30 | 0.49 | 0.30 |
| pnpm | 0.64 | 2.75 | 0.56 | 0.71 | 0.53 | 1.05 | 0.51 |
| vlt | 1.19 | 2.55 | 0.67 | 1.13 | 0.96 | 2.97 | 0.96 |
| yarn (zpm) | 0.81 | 5.54 | 0.55 | 1.45 | 0.64 | 2.57 | 0.80 |
| yarn (berry) | 5.36 | 9.91 | 3.42 | 8.78 | 4.51 | 14.43 | 4.94 |
| npm | 7.44 | 14.62 | 4.50 | 11.97 | 5.82 | 13.10 | 5.42 |
| yarn | 10.61 | 28.73 | 9.82 | 19.35 | 8.29 | 18.13 | 8.30 |

## Install footprint

### Package count

Packages each tool installed, counted from the installed tree after the run.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| aube | 277 | 1622 | 1342 | 355 | 448 | 58 | 431 |
| bnpm | 277 | 1627 | 1341 | 355 | 437 | 58 | 435 |
| bun | 277 | 1688 | 1595 | 363 | 465 | 58 | 448 |
| upm | 277 | 1639 | 1352 | 355 | 438 | 58 | 435 |
| deno | 280 | 1559 | 1338 | 359 | 446 | 59 | 432 |
| pnpm | 277 | 1787 | 1341 | 355 | 447 | 58 | 433 |
| vlt | 277 | 1599 | 1345 | 355 | 440 | 59 | 432 |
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

