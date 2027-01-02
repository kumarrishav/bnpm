---
title: "Package managers — vltpkg/benchmarks with bnpm 0.3.3"
scenario: "cache"
---

1. [vltpkg/benchmarks with bnpm 0.3.3](README.md)
2. Package managers
3. cache

cache

# `bnpm (global store)` is fastest at 43ms, 268.0× faster than `npm`.

The package cache is warm. Nothing else is: no lockfile, no node_modules.

Mean install time across 7 fixtures, from the run of 2026-12-29 (run 2) on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

- Run: 2026-12-29 (run 2), one run (no trend window).
- Measured: mean install time across 7 fixtures, on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 43ms

bnpm (global store)

**Against npm**: 268.0×

faster, on the mean

**Fixtures won**: 7 / 7

where bnpm (global store) was fastest outright

**Spread**: 351.6×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added twice: its default layout (bnpm) and its opt-in global store (bnpm (global store), the same binary with --global-store); every result file is in bench/vlt/run2/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bnpm (global store) | bnpmgvs | 0.043 | 155.6% | 268.0× faster | 7/7 | 0.3.3, --global-store |
| 2 | aube | aube | 0.63 | 166.6% | 18.5× faster | 7/7 | 2.14.0 |
| 3 | bnpm | bnpm | 0.715 | 32.4% | 16.3× faster | 7/7 | 0.3.3 (Blood 0.0.26) |
| 4 | bun | bun | 0.825 | 5.0% | 14.1× faster | 7/7 | 1.5.0 |
| 5 | deno | deno | 0.953 | 23.9% | 12.2× faster | 7/7 | 2.9.10 |
| 6 | upm | upm | 1.101 | 5.0% | 10.6× faster | 7/7 | 1.5.1 |
| 7 | pnpm | pnpm | 1.193 | 22.7% | 9.8× faster | 7/7 | 12.31.0 |
| 8 | vlt | vlt | 1.249 | 15.7% | 9.3× faster | 7/7 | 1.10.1 |
| 9 | yarn (zpm) | zpm | 3.521 | 4.4% | 3.3× faster | 7/7 | 6.0.0-rc.20 |
| 10 | yarn (berry) | berry | 6.636 | 8.8% | 1.76× faster | 7/7 | 4.19.0 |
| 11 | npm | npm | 11.657 | 3.0% | baseline | 7/7 | 12.2.3 |
| 12 | yarn | yarn | 15.295 | 5.0% | 1.31× slower | 7/7 | 1.22.22 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 43ms | 268.0× faster |
| aube | 630ms | 18.5× faster |
| bnpm | 715ms | 16.3× faster |
| bun | 825ms | 14.1× faster |
| deno | 953ms | 12.2× faster |
| upm | 1.1s | 10.6× faster |
| pnpm | 1.19s | 9.8× faster |
| vlt | 1.25s | 9.3× faster |
| yarn (zpm) | 3.52s | 3.3× faster |
| yarn (berry) | 6.64s | 1.76× faster |
| npm | 11.7s | baseline |
| yarn | 15.3s | 1.31× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 13ms | 318.8× faster |
| bnpm | 65ms | 64.8× faster |
| bun | 66ms | 63.8× faster |
| aube | 171ms | 24.8× faster |
| deno | 172ms | 24.7× faster |
| pnpm | 333ms | 12.7× faster |
| upm | 368ms | 11.5× faster |
| vlt | 499ms | 8.5× faster |
| yarn (zpm) | 542ms | 7.8× faster |
| yarn (berry) | 2.23s | 1.90× faster |
| yarn | 3.98s | 1.07× faster |
| npm | 4.24s | baseline |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 192ms | 225.7× faster |
| aube | 2.59s | 16.7× faster |
| bnpm | 4.37s | 9.9× faster |
| upm | 4.52s | 9.6× faster |
| vlt | 4.88s | 8.9× faster |
| deno | 4.99s | 8.7× faster |
| bun | 5.1s | 8.5× faster |
| pnpm | 5.5s | 7.9× faster |
| yarn (zpm) | 18.8s | 2.3× faster |
| yarn (berry) | 26s | 1.67× faster |
| npm | 43.3s | baseline |
| yarn | 59.3s | 1.37× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 43ms | 248.0× faster |
| bun | 276ms | 38.4× faster |
| bnpm | 294ms | 36.1× faster |
| deno | 517ms | 20.5× faster |
| aube | 620ms | 17.1× faster |
| pnpm | 1.1s | 9.7× faster |
| upm | 1.1s | 9.6× faster |
| vlt | 1.33s | 8.0× faster |
| yarn (zpm) | 1.8s | 5.9× faster |
| yarn (berry) | 6.09s | 1.74× faster |
| npm | 10.6s | baseline |
| yarn | 20.6s | 1.94× slower |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 16ms | 542.9× faster |
| bnpm | 114ms | 74.2× faster |
| bun | 135ms | 62.7× faster |
| deno | 420ms | 20.2× faster |
| aube | 425ms | 19.9× faster |
| pnpm | 472ms | 18.0× faster |
| upm | 566ms | 15.0× faster |
| vlt | 609ms | 13.9× faster |
| yarn (zpm) | 1.45s | 5.9× faster |
| yarn (berry) | 4.81s | 1.76× faster |
| npm | 8.47s | baseline |
| yarn | 10.1s | 1.20× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 18ms | 315.4× faster |
| bnpm | 78ms | 75.0× faster |
| bun | 82ms | 70.8× faster |
| deno | 237ms | 24.5× faster |
| aube | 240ms | 24.2× faster |
| pnpm | 433ms | 13.4× faster |
| upm | 520ms | 11.2× faster |
| vlt | 616ms | 9.4× faster |
| yarn (zpm) | 791ms | 7.3× faster |
| yarn (berry) | 2.94s | 1.98× faster |
| yarn | 4.99s | 1.17× faster |
| npm | 5.81s | baseline |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 6ms | 272.7× faster |
| bnpm | 16ms | 110.1× faster |
| bun | 20ms | 86.6× faster |
| deno | 65ms | 26.4× faster |
| aube | 93ms | 18.5× faster |
| pnpm | 116ms | 14.8× faster |
| upm | 169ms | 10.2× faster |
| vlt | 290ms | 5.9× faster |
| yarn (zpm) | 337ms | 5.1× faster |
| yarn (berry) | 1.25s | 1.37× faster |
| yarn | 1.47s | 1.17× faster |
| npm | 1.72s | baseline |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 16ms | 458.1× faster |
| bnpm | 71ms | 104.5× faster |
| bun | 94ms | 79.4× faster |
| deno | 275ms | 27.2× faster |
| aube | 277ms | 26.9× faster |
| pnpm | 401ms | 18.6× faster |
| upm | 460ms | 16.2× faster |
| vlt | 523ms | 14.3× faster |
| yarn (zpm) | 924ms | 8.1× faster |
| yarn (berry) | 3.18s | 2.3× faster |
| yarn | 6.57s | 1.14× faster |
| npm | 7.46s | baseline |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 0.013 | 0.192 | 0.043 | 0.016 | 0.018 | 0.006 | 0.016 |
| aube | 0.171 | 2.586 | 0.62 | 0.425 | 0.24 | 0.093 | 0.277 |
| bnpm | 0.065 | 4.366 | 0.294 | 0.114 | 0.078 | 0.016 | 0.071 |
| bun | 0.066 | 5.101 | 0.276 | 0.135 | 0.082 | 0.02 | 0.094 |
| deno | 0.172 | 4.988 | 0.517 | 0.42 | 0.237 | 0.065 | 0.275 |
| upm | 0.368 | 4.525 | 1.103 | 0.566 | 0.52 | 0.169 | 0.46 |
| pnpm | 0.333 | 5.496 | 1.096 | 0.472 | 0.433 | 0.116 | 0.401 |
| vlt | 0.499 | 4.878 | 1.33 | 0.609 | 0.616 | 0.29 | 0.523 |
| yarn (zpm) | 0.542 | 18.807 | 1.799 | 1.448 | 0.791 | 0.337 | 0.924 |
| yarn (berry) | 2.231 | 25.95 | 6.087 | 4.809 | 2.94 | 1.253 | 3.18 |
| npm | 4.242 | 43.279 | 10.613 | 8.474 | 5.813 | 1.717 | 7.46 |
| yarn | 3.981 | 59.291 | 20.615 | 10.149 | 4.985 | 1.47 | 6.569 |

## Per-package install time

Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.

### Per-package time by tool

Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.

| Tool | Per package | Against npm |
| --- | --- | --- |
| bnpm (global store) | 0.1ms | 297.9× faster |
| bnpm | 0.6ms | 31.5× faster |
| bun | 0.6ms | 28.2× faster |
| aube | 0.9ms | 19.2× faster |
| deno | 1.1ms | 16.7× faster |
| pnpm | 1.5ms | 12.4× faster |
| upm | 1.7ms | 11.0× faster |
| vlt | 2.2ms | 8.5× faster |
| yarn (zpm) | 3.3ms | 5.5× faster |
| yarn (berry) | 10.7ms | 1.71× faster |
| npm | 18.3ms | baseline |
| yarn | 20.0ms | 1.09× slower |

### Per-package time data

Milliseconds per installed package, per fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 0.05 | 0.12 | 0.03 | 0.04 | 0.04 | 0.11 | 0.04 |
| aube | 0.62 | 1.59 | 0.46 | 1.20 | 0.54 | 1.60 | 0.64 |
| bnpm | 0.24 | 2.67 | 0.22 | 0.32 | 0.18 | 0.27 | 0.16 |
| bun | 0.24 | 3.02 | 0.17 | 0.37 | 0.18 | 0.34 | 0.21 |
| deno | 0.61 | 3.20 | 0.39 | 1.17 | 0.53 | 1.10 | 0.64 |
| upm | 1.33 | 2.76 | 0.82 | 1.59 | 1.19 | 2.91 | 1.06 |
| pnpm | 1.20 | 3.08 | 0.82 | 1.33 | 0.97 | 2.01 | 0.93 |
| vlt | 1.80 | 3.05 | 0.99 | 1.71 | 1.40 | 4.91 | 1.21 |
| yarn (zpm) | 1.96 | 6.68 | 1.16 | 3.99 | 1.63 | 5.62 | 2.04 |
| yarn (berry) | 8.08 | 13.68 | 4.43 | 13.29 | 6.56 | 21.61 | 7.15 |
| npm | 15.31 | 23.07 | 7.26 | 23.35 | 12.89 | 29.60 | 16.36 |
| yarn | 14.27 | 32.31 | 14.83 | 27.80 | 11.05 | 24.92 | 14.63 |

## Install footprint

### Package count

Packages each tool installed, counted from the installed tree after the run.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 277 | 1638 | 1341 | 355 | 437 | 58 | 435 |
| aube | 277 | 1624 | 1342 | 355 | 448 | 58 | 431 |
| bnpm | 277 | 1638 | 1341 | 355 | 437 | 58 | 435 |
| bun | 277 | 1688 | 1595 | 363 | 465 | 58 | 448 |
| deno | 280 | 1559 | 1338 | 359 | 450 | 59 | 432 |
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

