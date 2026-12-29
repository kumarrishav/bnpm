---
title: "Package managers — vltpkg/benchmarks with bnpm (fixes applied to bnpm only)"
scenario: "lockfile"
---

1. [vltpkg/benchmarks with bnpm (fixes applied to bnpm only)](README.md)
2. Package managers
3. lockfile

lockfile

# `bnpm` is fastest at 1.61s, 4.7× faster than `npm`.

A lockfile pins the graph, but nothing is cached and nothing is installed. Resolution is skipped; download is not.

Mean install time across 7 fixtures, from the run of 2026-12-29 on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

- Run: 2026-12-29, one run (no trend window).
- Measured: mean install time across 7 fixtures, on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 1.61s

bnpm

**Against npm**: 4.7×

faster, on the mean

**Fixtures won**: 1 / 7

where bnpm was fastest outright

**Spread**: 16.4×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added the way upm is; every result file is in bench/vlt/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bnpm | bnpm | 1.612 | 22.5% | 4.7× faster | 7/7 | 0.3.1 @ 54244c3 (mixed, see caveats) |
| 2 | bun | bun | 1.762 | 14.8% | 4.3× faster | 7/7 | 1.5.0 |
| 3 | aube | aube | 2.062 | 12.1% | 3.7× faster | 7/7 | 2.14.0 |
| 4 | deno | deno | 2.524 | 8.0% | 3.0× faster | 7/7 | 2.9.10 |
| 5 | vlt | vlt | 3.128 | 3.1% | 2.4× faster | 7/7 | 1.10.1 |
| 6 | pnpm | pnpm | 3.804 | 10.9% | 2.00× faster | 7/7 | 12.31.0 |
| 7 | upm | upm | 4.288 | 6.2% | 1.77× faster | 7/7 | 1.5.1 |
| 8 | yarn (zpm) | zpm | 4.546 | 1.5% | 1.67× faster | 7/7 | 6.0.0-rc.25 |
| 9 | npm | npm | 7.595 | 1.7% | baseline | 7/7 | 12.2.3 |
| 10 | yarn (berry) | berry | 10.37 | 4.7% | 1.37× slower | 7/7 | 4.19.0 |
| 11 | yarn | yarn | 26.424 | 1.6% | 3.5× slower | 7/7 | 1.22.22 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm | 1.61s | 4.7× faster |
| bun | 1.76s | 4.3× faster |
| aube | 2.06s | 3.7× faster |
| deno | 2.52s | 3.0× faster |
| vlt | 3.13s | 2.4× faster |
| pnpm | 3.8s | 2.00× faster |
| upm | 4.29s | 1.77× faster |
| yarn (zpm) | 4.55s | 1.67× faster |
| npm | 7.59s | baseline |
| yarn (berry) | 10.4s | 1.37× slower |
| yarn | 26.4s | 3.5× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 394ms | 7.5× faster |
| bnpm | 462ms | 6.4× faster |
| aube | 658ms | 4.5× faster |
| yarn (zpm) | 663ms | 4.4× faster |
| deno | 931ms | 3.2× faster |
| pnpm | 1.25s | 2.3× faster |
| vlt | 1.52s | 1.93× faster |
| upm | 1.57s | 1.87× faster |
| npm | 2.94s | baseline |
| yarn (berry) | 3.44s | 1.17× slower |
| yarn | 11.9s | 4.1× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm | 7.15s | 3.8× faster |
| deno | 8.26s | 3.2× faster |
| bun | 8.89s | 3.0× faster |
| aube | 8.93s | 3.0× faster |
| vlt | 9.17s | 2.9× faster |
| pnpm | 14.9s | 1.80× faster |
| upm | 15.2s | 1.76× faster |
| yarn (zpm) | 24.4s | 1.10× faster |
| npm | 26.8s | baseline |
| yarn (berry) | 37.8s | 1.41× slower |
| yarn | 90.9s | 3.4× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 1.15s | 7.8× faster |
| bnpm | 1.42s | 6.3× faster |
| aube | 1.77s | 5.0× faster |
| yarn (zpm) | 2.23s | 4.0× faster |
| pnpm | 3.19s | 2.8× faster |
| deno | 3.24s | 2.8× faster |
| vlt | 4.45s | 2.0× faster |
| upm | 5.46s | 1.63× faster |
| npm | 8.92s | baseline |
| yarn (berry) | 9.72s | 1.09× slower |
| yarn | 23.6s | 2.6× slower |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 764ms | 7.3× faster |
| bnpm | 904ms | 6.2× faster |
| aube | 1.17s | 4.8× faster |
| yarn (zpm) | 1.87s | 3.0× faster |
| vlt | 2.21s | 2.5× faster |
| deno | 2.39s | 2.3× faster |
| upm | 3.05s | 1.83× faster |
| pnpm | 3.05s | 1.83× faster |
| npm | 5.57s | baseline |
| yarn (berry) | 9.66s | 1.74× slower |
| yarn | 24.6s | 4.4× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 490ms | 8.0× faster |
| bnpm | 583ms | 6.8× faster |
| aube | 848ms | 4.6× faster |
| yarn (zpm) | 985ms | 4.0× faster |
| deno | 1.37s | 2.9× faster |
| pnpm | 1.62s | 2.4× faster |
| vlt | 1.99s | 1.98× faster |
| upm | 2.05s | 1.92× faster |
| npm | 3.94s | baseline |
| yarn (berry) | 4.54s | 1.15× slower |
| yarn | 17.9s | 4.5× slower |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 169ms | 6.6× faster |
| bnpm | 191ms | 5.8× faster |
| aube | 248ms | 4.5× faster |
| deno | 281ms | 4.0× faster |
| yarn (zpm) | 556ms | 2.00× faster |
| vlt | 597ms | 1.86× faster |
| pnpm | 626ms | 1.78× faster |
| upm | 654ms | 1.70× faster |
| npm | 1.11s | baseline |
| yarn (berry) | 2.18s | 1.97× slower |
| yarn | 3.82s | 3.4× slower |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 473ms | 8.2× faster |
| bnpm | 573ms | 6.8× faster |
| aube | 818ms | 4.7× faster |
| yarn (zpm) | 1.12s | 3.5× faster |
| deno | 1.2s | 3.2× faster |
| vlt | 1.96s | 1.98× faster |
| pnpm | 2.02s | 1.92× faster |
| upm | 2.04s | 1.90× faster |
| npm | 3.87s | baseline |
| yarn (berry) | 5.24s | 1.35× slower |
| yarn | 12.2s | 3.2× slower |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm | 0.462 | 7.149 | 1.423 | 0.904 | 0.583 | 0.191 | 0.573 |
| bun | 0.394 | 8.891 | 1.15 | 0.764 | 0.49 | 0.169 | 0.473 |
| aube | 0.658 | 8.927 | 1.772 | 1.166 | 0.848 | 0.248 | 0.818 |
| deno | 0.931 | 8.261 | 3.24 | 2.395 | 1.366 | 0.281 | 1.197 |
| vlt | 1.522 | 9.168 | 4.45 | 2.208 | 1.991 | 0.597 | 1.956 |
| pnpm | 1.253 | 14.864 | 3.193 | 3.05 | 1.619 | 0.626 | 2.021 |
| upm | 1.573 | 15.196 | 5.458 | 3.046 | 2.051 | 0.654 | 2.038 |
| yarn (zpm) | 0.663 | 24.392 | 2.232 | 1.875 | 0.985 | 0.556 | 1.117 |
| npm | 2.939 | 26.812 | 8.922 | 5.567 | 3.938 | 1.111 | 3.874 |
| yarn (berry) | 3.436 | 37.808 | 9.724 | 9.662 | 4.537 | 2.183 | 5.237 |
| yarn | 11.909 | 90.916 | 23.615 | 24.632 | 17.864 | 3.823 | 12.21 |

## Per-package install time

Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.

### Per-package time by tool

Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.

| Tool | Per package | Against npm |
| --- | --- | --- |
| bun | 2.1ms | 5.7× faster |
| bnpm | 2.2ms | 5.3× faster |
| aube | 2.9ms | 4.0× faster |
| deno | 4.0ms | 2.9× faster |
| yarn (zpm) | 4.5ms | 2.6× faster |
| vlt | 5.7ms | 2.1× faster |
| pnpm | 6.1ms | 1.93× faster |
| upm | 6.9ms | 1.72× faster |
| npm | 11.8ms | baseline |
| yarn (berry) | 18.0ms | 1.52× slower |
| yarn | 44.0ms | 3.7× slower |

### Per-package time data

Milliseconds per installed package, per fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm | 1.67 | 4.39 | 1.06 | 2.55 | 1.33 | 3.30 | 1.32 |
| bun | 1.42 | 5.27 | 0.72 | 2.10 | 1.05 | 2.91 | 1.06 |
| aube | 2.38 | 5.50 | 1.32 | 3.28 | 1.89 | 4.27 | 1.90 |
| deno | 3.33 | 5.30 | 2.42 | 6.67 | 3.06 | 4.76 | 2.77 |
| vlt | 5.49 | 5.73 | 3.31 | 6.22 | 4.53 | 10.12 | 4.53 |
| pnpm | 4.52 | 8.32 | 2.38 | 8.59 | 3.62 | 10.79 | 4.67 |
| upm | 5.68 | 9.27 | 4.04 | 8.58 | 4.68 | 11.27 | 4.68 |
| yarn (zpm) | 2.40 | 8.66 | 1.44 | 5.16 | 2.03 | 9.27 | 2.47 |
| npm | 10.61 | 14.29 | 6.11 | 15.34 | 8.73 | 19.16 | 8.50 |
| yarn (berry) | 12.45 | 19.93 | 7.08 | 26.69 | 10.13 | 37.64 | 11.77 |
| yarn | 42.68 | 49.55 | 16.99 | 67.49 | 39.61 | 64.79 | 27.19 |

## Install footprint

### Package count

Packages each tool installed, counted from the installed tree after the run.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm | 277 | 1627 | 1341 | 355 | 437 | 58 | 435 |
| bun | 277 | 1688 | 1595 | 363 | 465 | 58 | 448 |
| aube | 277 | 1624 | 1342 | 355 | 448 | 58 | 431 |
| deno | 280 | 1559 | 1338 | 359 | 447 | 59 | 432 |
| vlt | 277 | 1599 | 1345 | 355 | 440 | 59 | 432 |
| pnpm | 277 | 1787 | 1341 | 355 | 447 | 58 | 433 |
| upm | 277 | 1639 | 1352 | 355 | 438 | 58 | 435 |
| yarn (zpm) | 276 | 2817 | 1552 | 363 | 484 | 60 | 453 |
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

