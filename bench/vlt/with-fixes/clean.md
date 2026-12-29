---
title: "Package managers — vltpkg/benchmarks with bnpm (fixes applied to bnpm only)"
scenario: "clean"
---

1. [vltpkg/benchmarks with bnpm (fixes applied to bnpm only)](README.md)
2. Package managers
3. clean

clean

# `bnpm` is fastest at 2.24s.

The baseline, npm, did not complete every fixture here, so no figure is relative to it.

A first install on a fresh machine. Every package is resolved, downloaded and linked from scratch.

Mean install time across 7 fixtures, from the run of 2026-12-29 on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

- Run: 2026-12-29, one run (no trend window).
- Measured: mean install time across 7 fixtures, on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 2.24s

bnpm

**Against npm**: —

npm did not complete every fixture

**Fixtures won**: 2 / 7

where bnpm was fastest outright

**Spread**: 7.7×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added the way upm is; every result file is in bench/vlt/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bnpm | bnpm | 2.236 | 5.6% | — | 7/7 | 0.3.1 @ 54244c3 (mixed, see caveats) |
| 2 | bun | bun | 2.522 | 14.8% | — | 7/7 | 1.5.0 |
| 3 | aube | aube | 4.05 | 6.2% | — | 7/7 | 2.14.0 |
| 4 | deno | deno | 4.15 | 3.8% | — | 7/7 | 2.9.10 |
| 5 | pnpm | pnpm | 4.761 | 2.0% | — | 7/7 | 12.31.0 |
| 6 | upm | upm | 6.231 | 2.1% | — | 7/7 | 1.5.1 |
| 7 | yarn (zpm) | zpm | 6.301 | 4.1% | — | 7/7 | 6.0.0-rc.25 |
| 8 | vlt | vlt | 7.545 | 2.1% | — | 7/7 | 1.10.1 |
| 9 | yarn (berry) | berry | 17.235 | 1.8% | — | 7/7 | 4.19.0 |

Partial (did not complete every fixture, so not ranked):

| Tool | Mean (s) | Fixtures |
| --- | --- | --- |
| npm | 18.24 | 6/7 |
| yarn | 34.228 | 6/7 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm | 2.24s | — |
| bun | 2.52s | — |
| aube | 4.05s | — |
| deno | 4.15s | — |
| pnpm | 4.76s | — |
| upm | 6.23s | — |
| yarn (zpm) | 6.3s | — |
| vlt | 7.54s | — |
| yarn (berry) | 17.2s | — |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 726ms | 17.3× faster |
| bnpm | 799ms | 15.7× faster |
| yarn (zpm) | 1.32s | 9.5× faster |
| aube | 1.63s | 7.7× faster |
| pnpm | 1.88s | 6.7× faster |
| deno | 2.17s | 5.8× faster |
| upm | 3.18s | 3.9× faster |
| vlt | 3.69s | 3.4× faster |
| yarn (berry) | 5.25s | 2.4× faster |
| npm | 12.5s | baseline |
| yarn | 13.2s | 1.05× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm | 8.98s | — |
| bun | 11.8s | — |
| deno | 12.7s | — |
| aube | 15.6s | — |
| pnpm | 18s | — |
| upm | 20s | — |
| vlt | 22.7s | — |
| yarn (zpm) | 30.9s | — |
| yarn (berry) | 66.3s | — |
| yarn | 112s | — |
| npm | DNF (exit 1) | — |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 1.66s | 20.9× faster |
| bnpm | 2.09s | 16.6× faster |
| aube | 2.97s | 11.7× faster |
| deno | 2.98s | 11.6× faster |
| yarn (zpm) | 3.32s | 10.4× faster |
| pnpm | 3.87s | 9.0× faster |
| upm | 6.83s | 5.1× faster |
| vlt | 8.7s | 4.0× faster |
| yarn (berry) | 14.1s | 2.5× faster |
| yarn | 30.4s | 1.14× faster |
| npm | 34.6s | baseline |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm | 1.33s | 13.7× faster |
| bun | 1.35s | 13.5× faster |
| aube | 2.6s | 7.0× faster |
| yarn (zpm) | 3.28s | 5.6× faster |
| pnpm | 3.57s | 5.1× faster |
| deno | 3.83s | 4.8× faster |
| upm | 4.51s | 4.0× faster |
| vlt | 5.39s | 3.4× faster |
| yarn (berry) | 14.5s | 1.26× faster |
| npm | 18.2s | baseline |
| yarn | 28.3s | 1.55× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 765ms | 23.2× faster |
| bnpm | 998ms | 17.8× faster |
| yarn (zpm) | 1.66s | 10.7× faster |
| pnpm | 1.95s | 9.1× faster |
| aube | 1.96s | 9.1× faster |
| deno | 2.37s | 7.5× faster |
| upm | 3.46s | 5.1× faster |
| vlt | 4.57s | 3.9× faster |
| yarn (berry) | 7s | 2.5× faster |
| npm | 17.7s | baseline |
| yarn | DNF (exit 1) | — |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 336ms | 15.5× faster |
| bnpm | 354ms | 14.7× faster |
| yarn (zpm) | 1.09s | 4.8× faster |
| pnpm | 1.21s | 4.3× faster |
| aube | 1.22s | 4.3× faster |
| deno | 1.5s | 3.5× faster |
| upm | 1.61s | 3.2× faster |
| vlt | 2.06s | 2.5× faster |
| yarn (berry) | 3.32s | 1.57× faster |
| yarn | 4.79s | 1.09× faster |
| npm | 5.21s | baseline |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 1.01s | 20.9× faster |
| bnpm | 1.1s | 19.2× faster |
| aube | 2.33s | 9.1× faster |
| yarn (zpm) | 2.51s | 8.4× faster |
| pnpm | 2.87s | 7.4× faster |
| deno | 3.53s | 6.0× faster |
| upm | 4.07s | 5.2× faster |
| vlt | 5.68s | 3.7× faster |
| yarn (berry) | 10.2s | 2.1× faster |
| yarn | 16.4s | 1.28× faster |
| npm | 21.1s | baseline |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm | 0.799 | 8.984 | 2.09 | 1.329 | 0.998 | 0.354 | 1.099 |
| bun | 0.726 | 11.814 | 1.655 | 1.352 | 0.765 | 0.336 | 1.009 |
| aube | 1.635 | 15.649 | 2.969 | 2.598 | 1.957 | 1.217 | 2.327 |
| deno | 2.171 | 12.662 | 2.978 | 3.833 | 2.373 | 1.502 | 3.529 |
| pnpm | 1.879 | 17.98 | 3.866 | 3.575 | 1.951 | 1.21 | 2.866 |
| upm | 3.177 | 19.954 | 6.829 | 4.506 | 3.464 | 1.612 | 4.074 |
| yarn (zpm) | 1.325 | 30.922 | 3.318 | 3.285 | 1.659 | 1.088 | 2.511 |
| vlt | 3.694 | 22.721 | 8.699 | 5.39 | 4.568 | 2.056 | 5.685 |
| yarn (berry) | 5.251 | 66.307 | 14.069 | 14.498 | 6.999 | 3.32 | 10.2 |
| npm | 12.531 | DNF | 34.613 | 18.243 | 17.729 | 5.214 | 21.107 |
| yarn | 13.212 | 112.211 | 30.41 | 28.296 | DNF | 4.794 | 16.443 |

#### DNF

- npm: Babylon.js (exit 1)
- yarn: Nuxt (exit 1)

## Per-package install time

Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.

### Per-package time by tool

Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.

| Tool | Per package | Against npm |
| --- | --- | --- |
| bun | 3.4ms | — |
| bnpm | 3.5ms | — |
| yarn (zpm) | 7.7ms | — |
| aube | 8.0ms | — |
| pnpm | 8.8ms | — |
| deno | 9.7ms | — |
| upm | 12.4ms | — |
| vlt | 15.4ms | — |
| yarn (berry) | 28.6ms | — |

### Per-package time data

Milliseconds per installed package, per fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm | 2.89 | 5.52 | 1.56 | 3.74 | 2.28 | 6.10 | 2.53 |
| bun | 2.62 | 7.00 | 1.04 | 3.72 | 1.64 | 5.79 | 2.25 |
| aube | 5.90 | 9.60 | 2.21 | 7.32 | 4.37 | 20.97 | 5.40 |
| deno | 7.75 | 8.12 | 2.23 | 10.68 | 5.27 | 25.46 | 8.17 |
| pnpm | 6.78 | 10.06 | 2.88 | 10.07 | 4.36 | 20.87 | 6.62 |
| upm | 11.47 | 12.17 | 5.05 | 12.69 | 7.91 | 27.79 | 9.37 |
| yarn (zpm) | 4.80 | 10.98 | 2.14 | 9.05 | 3.43 | 18.14 | 5.54 |
| vlt | 13.34 | 14.21 | 6.47 | 15.18 | 10.38 | 34.84 | 13.16 |
| yarn (berry) | 19.03 | 34.95 | 10.25 | 40.05 | 15.62 | 57.23 | 22.92 |
| npm | 45.24 | — | 23.69 | 50.26 | 39.31 | 89.90 | 46.29 |
| yarn | 47.35 | 61.15 | 21.88 | 77.52 | — | 81.25 | 36.62 |

## Install footprint

### Package count

Packages each tool installed, counted from the installed tree after the run.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm | 277 | 1627 | 1341 | 355 | 437 | 58 | 435 |
| bun | 277 | 1688 | 1595 | 363 | 465 | 58 | 448 |
| aube | 277 | 1630 | 1342 | 355 | 448 | 58 | 431 |
| deno | 280 | 1559 | 1338 | 359 | 450 | 59 | 432 |
| pnpm | 277 | 1787 | 1341 | 355 | 447 | 58 | 433 |
| upm | 277 | 1639 | 1352 | 355 | 438 | 58 | 435 |
| yarn (zpm) | 276 | 2817 | 1552 | 363 | 484 | 60 | 453 |
| vlt | 277 | 1599 | 1345 | 355 | 440 | 59 | 432 |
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

