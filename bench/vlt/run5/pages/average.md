---
title: "Package managers — vltpkg/benchmarks with bnpm 0.4.4"
scenario: "average"
---

1. [vltpkg/benchmarks with bnpm 0.4.4](README.md)
2. Package managers
3. average

average

- derived
- mean of 13 scenarios

# `bnpm (global store)` is fastest at 345ms, 15.8× faster than `npm`.

Every tool across all of this benchmark's scenarios at once.

Mean install time across 7 fixtures, averaged over 13 scenarios, from the run of 2027-01-02 (run 5) on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

Mean of: clean, cache, lockfile, node_modules, cache+lockfile, cache+node_modules, lockfile+node_modules, cache+lockfile+node_modules, ci, add-singleton, remove-singleton, add-overlap, remove-overlap.

- Run: 2027-01-02 (run 5), one run (no trend window).
- Measured: mean install time across 7 fixtures, averaged over 13 scenarios (derived, not measured), on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 345ms

bnpm (global store)

**Against npm**: 15.8×

faster, on the mean

**Fixtures won**: 7 / 7

where bnpm (global store) was fastest outright

**Spread**: 33.5×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added twice: its default layout (bnpm) and its opt-in global store (bnpm (global store), the same binary with --global-store); every result file is in bench/vlt/run5/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bnpm (global store) | bnpmgvs | 0.345 | 20.3% | 15.8× faster | 7/7 | 0.4.4, --global-store |
| 2 | bnpm | bnpm | 0.596 | 18.5% | 9.1× faster | 7/7 | 0.4.4 (Blood 0.0.30) |
| 3 | bun | bun | 0.679 | 34.2% | 8.0× faster | 7/7 | 1.5.0 |
| 4 | deno | deno | 0.821 | 21.2% | 6.6× faster | 7/7 | 2.9.10 |
| 5 | aube | aube | 0.932 | 39.0% | 5.8× faster | 7/7 | 2.14.0 |
| 6 | pnpm | pnpm | 1.132 | 14.0% | 4.8× faster | 7/7 | 12.31.0 |
| 7 | upm | upm | 1.277 | 9.2% | 4.3× faster | 7/7 | 1.5.1 |
| 8 | vlt | vlt | 1.37 | 13.9% | 4.0× faster | 7/7 | 1.10.1 |
| 9 | yarn (zpm) | zpm | 2.645 | 25.3% | 2.1× faster | 7/7 | 6.0.0-rc.20 |
| 10 | npm | npm | 5.448 | 6.2% | baseline | 7/7 | 12.2.3 |
| 11 | yarn (berry) | berry | 6.042 | 5.9% | 1.11× slower | 7/7 | 4.19.0 |
| 12 | yarn | yarn | 11.559 | 9.0% | 2.1× slower | 7/7 | 1.22.22 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 345ms | 15.8× faster |
| bnpm | 596ms | 9.1× faster |
| bun | 679ms | 8.0× faster |
| deno | 821ms | 6.6× faster |
| aube | 932ms | 5.8× faster |
| pnpm | 1.13s | 4.8× faster |
| upm | 1.28s | 4.3× faster |
| vlt | 1.37s | 4.0× faster |
| yarn (zpm) | 2.65s | 2.1× faster |
| npm | 5.45s | baseline |
| yarn (berry) | 6.04s | 1.11× slower |
| yarn | 11.6s | 2.1× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 100ms | 24.0× faster |
| bnpm | 118ms | 20.2× faster |
| bun | 180ms | 13.3× faster |
| deno | 262ms | 9.2× faster |
| pnpm | 322ms | 7.4× faster |
| aube | 361ms | 6.6× faster |
| upm | 511ms | 4.7× faster |
| yarn (zpm) | 561ms | 4.3× faster |
| vlt | 656ms | 3.7× faster |
| yarn (berry) | 2.06s | 1.16× faster |
| npm | 2.4s | baseline |
| yarn | 4.28s | 1.79× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 1.56s | 11.1× faster |
| deno | 3.09s | 5.6× faster |
| bnpm | 3.13s | 5.5× faster |
| bun | 3.34s | 5.2× faster |
| aube | 3.75s | 4.6× faster |
| vlt | 4.19s | 4.1× faster |
| upm | 4.42s | 3.9× faster |
| pnpm | 4.82s | 3.6× faster |
| yarn (zpm) | 12.1s | 1.43× faster |
| npm | 17.4s | baseline |
| yarn (berry) | 21.7s | 1.25× slower |
| yarn | 42.8s | 2.5× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 258ms | 24.3× faster |
| bnpm | 356ms | 17.6× faster |
| bun | 425ms | 14.7× faster |
| deno | 740ms | 8.5× faster |
| aube | 842ms | 7.5× faster |
| pnpm | 922ms | 6.8× faster |
| upm | 1.53s | 4.1× faster |
| yarn (zpm) | 1.54s | 4.1× faster |
| vlt | 1.68s | 3.7× faster |
| yarn (berry) | 5.79s | 1.08× faster |
| npm | 6.28s | baseline |
| yarn | 11.9s | 1.89× slower |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 179ms | 21.5× faster |
| bnpm | 207ms | 18.5× faster |
| bun | 310ms | 12.4× faster |
| aube | 408ms | 9.4× faster |
| pnpm | 689ms | 5.6× faster |
| deno | 724ms | 5.3× faster |
| upm | 849ms | 4.5× faster |
| vlt | 856ms | 4.5× faster |
| yarn (zpm) | 1.78s | 2.2× faster |
| npm | 3.83s | baseline |
| yarn (berry) | 4.96s | 1.29× slower |
| yarn | 8.85s | 2.3× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 136ms | 26.4× faster |
| bnpm | 156ms | 23.0× faster |
| bun | 189ms | 19.0× faster |
| deno | 362ms | 9.9× faster |
| aube | 442ms | 8.1× faster |
| pnpm | 473ms | 7.6× faster |
| upm | 679ms | 5.3× faster |
| yarn (zpm) | 823ms | 4.3× faster |
| vlt | 923ms | 3.9× faster |
| yarn (berry) | 2.84s | 1.26× faster |
| npm | 3.58s | baseline |
| yarn | 6.24s | 1.74× slower |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 48ms | 20.9× faster |
| bnpm | 49ms | 20.8× faster |
| bun | 74ms | 13.7× faster |
| deno | 118ms | 8.6× faster |
| pnpm | 144ms | 7.0× faster |
| upm | 229ms | 4.4× faster |
| aube | 261ms | 3.9× faster |
| vlt | 367ms | 2.8× faster |
| yarn (zpm) | 445ms | 2.3× faster |
| npm | 1.01s | baseline |
| yarn (berry) | 1.32s | 1.30× slower |
| yarn | 1.45s | 1.43× slower |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm (global store) | 135ms | 27.2× faster |
| bnpm | 159ms | 23.1× faster |
| bun | 236ms | 15.5× faster |
| deno | 455ms | 8.1× faster |
| aube | 465ms | 7.9× faster |
| pnpm | 553ms | 6.6× faster |
| upm | 717ms | 5.1× faster |
| vlt | 914ms | 4.0× faster |
| yarn (zpm) | 1.23s | 3.0× faster |
| yarn (berry) | 3.63s | 1.01× faster |
| npm | 3.67s | baseline |
| yarn | 5.4s | 1.47× slower |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm (global store) | 0.1 | 1.562 | 0.258 | 0.179 | 0.136 | 0.048 | 0.135 |
| bnpm | 0.118 | 3.129 | 0.356 | 0.207 | 0.156 | 0.049 | 0.159 |
| bun | 0.18 | 3.336 | 0.425 | 0.31 | 0.189 | 0.074 | 0.236 |
| deno | 0.262 | 3.086 | 0.74 | 0.724 | 0.362 | 0.118 | 0.455 |
| aube | 0.361 | 3.745 | 0.842 | 0.408 | 0.442 | 0.261 | 0.465 |
| pnpm | 0.322 | 4.825 | 0.922 | 0.689 | 0.473 | 0.144 | 0.553 |
| upm | 0.511 | 4.422 | 1.531 | 0.849 | 0.679 | 0.229 | 0.717 |
| vlt | 0.656 | 4.195 | 1.682 | 0.856 | 0.923 | 0.367 | 0.914 |
| yarn (zpm) | 0.561 | 12.138 | 1.54 | 1.782 | 0.823 | 0.445 | 1.228 |
| npm | 2.396 | 17.358 | 6.275 | 3.835 | 3.579 | 1.014 | 3.675 |
| yarn (berry) | 2.058 | 21.7 | 5.789 | 4.962 | 2.835 | 1.323 | 3.629 |
| yarn | 4.282 | 42.837 | 11.862 | 8.849 | 6.237 | 1.451 | 5.396 |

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

