---
title: "Package managers — vltpkg/benchmarks with bnpm 0.3.3"
scenario: "cache+lockfile"
---

1. [vltpkg/benchmarks with bnpm 0.3.3](README.md)
2. Package managers
3. cache+lockfile

cache+lockfile

# `bnpm (global store)` is fastest at 35ms, 184.2× faster than `npm`.

Cache and lockfile both warm. No node_modules to reuse.

Mean install time across 7 fixtures, from the run of 2026-12-29 (run 2) on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

- Run: 2026-12-29 (run 2), one run (no trend window).
- Measured: mean install time across 7 fixtures, on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 35ms

bnpm (global store)

**Against npm**: 184.2×

faster, on the mean

**Fixtures won**: 7 / 7

where bnpm (global store) was fastest outright

**Spread**: 349.5×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added twice: its default layout (bnpm) and its opt-in global store (bnpm (global store), the same binary with --global-store); every result file is in bench/vlt/run2/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bnpm (global store) | bnpmgvs | 0.035 | 97.3% | 184.2× faster | 7/7 | 0.3.3, --global-store |
| 2 | aube | aube | 0.108 | 63.5% | 59.1× faster | 7/7 | 2.14.0 |
| 3 | bnpm | bnpm | 0.641 | 32.4% | 10.0× faster | 7/7 | 0.3.3 (Blood 0.0.26) |
| 4 | deno | deno | 0.768 | 31.2% | 8.3× faster | 7/7 | 2.9.10 |
| 5 | bun | bun | 0.78 | 38.2% | 8.2× faster | 7/7 | 1.5.0 |
| 6 | upm | upm | 0.859 | 14.6% | 7.4× faster | 7/7 | 1.5.1 |
| 7 | pnpm | pnpm | 0.968 | 3.4% | 6.6× faster | 7/7 | 12.31.0 |
| 8 | vlt | vlt | 0.98 | 16.6% | 6.5× faster | 7/7 | 1.10.1 |
| 9 | yarn (zpm) | zpm | 2.784 | 8.2% | 2.3× faster | 7/7 | 6.0.0-rc.20 |
| 10 | yarn (berry) | berry | 4.741 | 1.8% | 1.35× faster | 7/7 | 4.19.0 |
| 11 | npm | npm | 6.398 | 1.1% | baseline | 7/7 | 12.2.3 |
| 12 | yarn | yarn | 12.14 | 6.6% | 1.90× slower | 7/7 | 1.22.22 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 35ms | 184.2× faster |
| aube | 108ms | 59.1× faster |
| bnpm | 641ms | 10.0× faster |
| deno | 768ms | 8.3× faster |
| bun | 780ms | 8.2× faster |
| upm | 859ms | 7.4× faster |
| pnpm | 968ms | 6.6× faster |
| vlt | 980ms | 6.5× faster |
| yarn (zpm) | 2.78s | 2.3× faster |
| yarn (berry) | 4.74s | 1.35× faster |
| npm | 6.4s | baseline |
| yarn | 12.1s | 1.90× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 14ms | 160.1× faster |
| aube | 43ms | 53.1× faster |
| bun | 61ms | 37.4× faster |
| bnpm | 70ms | 32.7× faster |
| deno | 112ms | 20.3× faster |
| pnpm | 191ms | 12.0× faster |
| upm | 241ms | 9.5× faster |
| yarn (zpm) | 323ms | 7.1× faster |
| vlt | 367ms | 6.2× faster |
| yarn (berry) | 1.64s | 1.39× faster |
| npm | 2.28s | baseline |
| yarn | 3.07s | 1.35× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 130ms | 200.0× faster |
| aube | 275ms | 94.9× faster |
| bnpm | 3.85s | 6.8× faster |
| upm | 4.07s | 6.4× faster |
| vlt | 4.27s | 6.1× faster |
| deno | 4.39s | 5.9× faster |
| bun | 4.9s | 5.3× faster |
| pnpm | 5.13s | 5.1× faster |
| yarn (zpm) | 16.3s | 1.60× faster |
| yarn (berry) | 18.7s | 1.40× faster |
| npm | 26.1s | baseline |
| yarn | 51.6s | 1.98× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 42ms | 137.6× faster |
| aube | 126ms | 46.2× faster |
| bun | 254ms | 23.0× faster |
| bnpm | 293ms | 19.9× faster |
| deno | 399ms | 14.7× faster |
| pnpm | 658ms | 8.9× faster |
| upm | 713ms | 8.2× faster |
| vlt | 833ms | 7.0× faster |
| yarn (zpm) | 893ms | 6.5× faster |
| yarn (berry) | 4.39s | 1.33× faster |
| npm | 5.85s | baseline |
| yarn | 14.7s | 2.5× slower |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 15ms | 312.4× faster |
| bun | 99ms | 47.8× faster |
| bnpm | 112ms | 42.3× faster |
| deno | 193ms | 24.6× faster |
| aube | 202ms | 23.5× faster |
| pnpm | 283ms | 16.8× faster |
| upm | 334ms | 14.2× faster |
| vlt | 426ms | 11.1× faster |
| yarn (zpm) | 941ms | 5.0× faster |
| yarn (berry) | 3.4s | 1.40× faster |
| npm | 4.74s | baseline |
| yarn | 7.24s | 1.53× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 18ms | 145.9× faster |
| aube | 42ms | 62.9× faster |
| bun | 67ms | 39.9× faster |
| bnpm | 76ms | 35.2× faster |
| deno | 134ms | 19.9× faster |
| pnpm | 235ms | 11.3× faster |
| upm | 297ms | 9.0× faster |
| vlt | 421ms | 6.3× faster |
| yarn (zpm) | 422ms | 6.3× faster |
| yarn (berry) | 2.08s | 1.28× faster |
| npm | 2.67s | baseline |
| yarn | 3.87s | 1.45× slower |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 6ms | 138.1× faster |
| bun | 14ms | 60.9× faster |
| bnpm | 15ms | 55.7× faster |
| aube | 24ms | 35.9× faster |
| deno | 30ms | 28.4× faster |
| pnpm | 67ms | 12.8× faster |
| upm | 103ms | 8.3× faster |
| vlt | 194ms | 4.4× faster |
| yarn (zpm) | 216ms | 4.0× faster |
| yarn | 678ms | 1.27× faster |
| npm | 861ms | baseline |
| yarn (berry) | 945ms | 1.10× slower |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 16ms | 142.0× faster |
| aube | 46ms | 50.2× faster |
| bun | 64ms | 36.3× faster |
| bnpm | 70ms | 32.9× faster |
| deno | 124ms | 18.6× faster |
| pnpm | 209ms | 11.1× faster |
| upm | 260ms | 8.9× faster |
| vlt | 355ms | 6.5× faster |
| yarn (zpm) | 410ms | 5.7× faster |
| yarn (berry) | 2.07s | 1.12× faster |
| npm | 2.32s | baseline |
| yarn | 3.83s | 1.65× slower |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 0.014 | 0.13 | 0.042 | 0.015 | 0.018 | 0.006 | 0.016 |
| aube | 0.043 | 0.275 | 0.126 | 0.202 | 0.042 | 0.024 | 0.046 |
| bnpm | 0.07 | 3.85 | 0.293 | 0.112 | 0.076 | 0.015 | 0.07 |
| deno | 0.112 | 4.387 | 0.399 | 0.193 | 0.134 | 0.03 | 0.124 |
| bun | 0.061 | 4.9 | 0.254 | 0.099 | 0.067 | 0.014 | 0.064 |
| upm | 0.241 | 4.065 | 0.713 | 0.334 | 0.297 | 0.103 | 0.26 |
| pnpm | 0.191 | 5.132 | 0.658 | 0.283 | 0.235 | 0.067 | 0.209 |
| vlt | 0.367 | 4.266 | 0.833 | 0.426 | 0.421 | 0.194 | 0.355 |
| yarn (zpm) | 0.323 | 16.283 | 0.893 | 0.941 | 0.422 | 0.216 | 0.41 |
| yarn (berry) | 1.636 | 18.675 | 4.392 | 3.396 | 2.08 | 0.945 | 2.066 |
| npm | 2.279 | 26.083 | 5.846 | 4.737 | 2.666 | 0.861 | 2.316 |
| yarn | 3.072 | 51.556 | 14.732 | 7.244 | 3.869 | 0.678 | 3.829 |

## Per-package install time

Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.

### Per-package time by tool

Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.

| Tool | Per package | Against npm |
| --- | --- | --- |
| bnpm (global store) | 0.1ms | 165.8× faster |
| aube | 0.2ms | 40.6× faster |
| bnpm | 0.5ms | 17.4× faster |
| bun | 0.6ms | 15.9× faster |
| deno | 0.7ms | 12.6× faster |
| pnpm | 1.0ms | 9.3× faster |
| upm | 1.1ms | 8.3× faster |
| vlt | 1.6ms | 6.0× faster |
| yarn (zpm) | 2.2ms | 4.2× faster |
| yarn (berry) | 7.7ms | 1.21× faster |
| npm | 9.3ms | baseline |
| yarn | 14.0ms | 1.51× slower |

### Per-package time data

Milliseconds per installed package, per fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 0.05 | 0.08 | 0.03 | 0.04 | 0.04 | 0.11 | 0.04 |
| aube | 0.15 | 0.17 | 0.09 | 0.57 | 0.09 | 0.41 | 0.11 |
| bnpm | 0.25 | 2.35 | 0.22 | 0.32 | 0.17 | 0.27 | 0.16 |
| deno | 0.40 | 2.81 | 0.30 | 0.54 | 0.30 | 0.51 | 0.29 |
| bun | 0.22 | 2.90 | 0.16 | 0.27 | 0.14 | 0.24 | 0.14 |
| upm | 0.87 | 2.48 | 0.53 | 0.94 | 0.68 | 1.78 | 0.60 |
| pnpm | 0.69 | 2.87 | 0.49 | 0.80 | 0.53 | 1.16 | 0.48 |
| vlt | 1.32 | 2.67 | 0.62 | 1.20 | 0.96 | 3.29 | 0.82 |
| yarn (zpm) | 1.17 | 5.78 | 0.58 | 2.59 | 0.87 | 3.60 | 0.90 |
| yarn (berry) | 5.93 | 9.84 | 3.20 | 9.38 | 4.64 | 16.30 | 4.64 |
| npm | 8.23 | 13.90 | 4.00 | 13.05 | 5.91 | 14.84 | 5.08 |
| yarn | 11.01 | 28.10 | 10.60 | 19.85 | 8.58 | 11.50 | 8.53 |

## Install footprint

### Package count

Packages each tool installed, counted from the installed tree after the run.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 277 | 1639 | 1341 | 355 | 437 | 58 | 435 |
| aube | 277 | 1624 | 1342 | 355 | 448 | 58 | 431 |
| bnpm | 277 | 1639 | 1341 | 355 | 437 | 58 | 435 |
| deno | 280 | 1559 | 1338 | 359 | 447 | 59 | 432 |
| bun | 277 | 1688 | 1595 | 363 | 465 | 58 | 448 |
| upm | 277 | 1639 | 1352 | 355 | 438 | 58 | 435 |
| pnpm | 277 | 1787 | 1341 | 355 | 447 | 58 | 433 |
| vlt | 277 | 1599 | 1345 | 355 | 440 | 59 | 432 |
| yarn (zpm) | 276 | 2817 | 1552 | 363 | 484 | 60 | 453 |
| yarn (berry) | 276 | 1897 | 1373 | 362 | 448 | 58 | 445 |
| npm | 277 | 1876 | 1461 | 363 | 451 | 58 | 456 |
| yarn | 279 | 1835 | 1390 | 365 | 451 | 59 | 449 |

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

