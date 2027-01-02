---
title: "Package managers — vltpkg/benchmarks with bnpm 0.3.3"
scenario: "add-overlap"
---

1. [vltpkg/benchmarks with bnpm 0.3.3](README.md)
2. Package managers
3. add-overlap

add-overlap

# `bun` is fastest at 76ms, 11.0× faster than `npm`.

Add one never-before-fetched package whose own dependencies are mostly already in the project's graph, so the tool must resolve and dedupe against what is installed.

Mean install time across 7 fixtures, from the run of 2026-12-29 (run 2) on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

- Run: 2026-12-29 (run 2), one run (no trend window).
- Measured: mean install time across 7 fixtures, on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 76ms

bun

**Against npm**: 11.0×

faster, on the mean

**Fixtures won**: 6 / 7

where bun was fastest outright

**Spread**: 28.4×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added twice: its default layout (bnpm) and its opt-in global store (bnpm (global store), the same binary with --global-store); every result file is in bench/vlt/run2/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bun | bun | 0.076 | 57.1% | 11.0× faster | 7/7 | 1.5.0 |
| 2 | bnpm | bnpm | 0.137 | 13.6% | 6.1× faster | 7/7 | 0.3.3 (Blood 0.0.26) |
| 3 | bnpm (global store) | bnpmgvs | 0.143 | 21.2% | 5.8× faster | 7/7 | 0.3.3, --global-store |
| 4 | deno | deno | 0.32 | 19.4% | 2.6× faster | 7/7 | 2.9.10 |
| 5 | aube | aube | 0.361 | 26.2% | 2.3× faster | 7/7 | 2.14.0 |
| 6 | yarn (zpm) | zpm | 0.564 | 10.5% | 1.48× faster | 7/7 | 6.0.0-rc.20 |
| 7 | vlt | vlt | 0.639 | 3.6% | 1.31× faster | 7/7 | 1.10.1 |
| 8 | pnpm | pnpm | 0.708 | 18.1% | 1.18× faster | 7/7 | 12.31.0 |
| 9 | upm | upm | 0.779 | 2.9% | 1.07× faster | 7/7 | 1.5.1 |
| 10 | npm | npm | 0.834 | 4.9% | baseline | 7/7 | 12.2.3 |
| 11 | yarn (berry) | berry | 1.434 | 1.8% | 1.72× slower | 7/7 | 4.19.0 |
| 12 | yarn | yarn | 2.155 | 3.1% | 2.6× slower | 7/7 | 1.22.22 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 76ms | 11.0× faster |
| bnpm | 137ms | 6.1× faster |
| bnpm (global store) | 143ms | 5.8× faster |
| deno | 320ms | 2.6× faster |
| aube | 361ms | 2.3× faster |
| yarn (zpm) | 564ms | 1.48× faster |
| vlt | 639ms | 1.31× faster |
| pnpm | 708ms | 1.18× faster |
| upm | 779ms | 1.07× faster |
| npm | 834ms | baseline |
| yarn (berry) | 1.43s | 1.72× slower |
| yarn | 2.16s | 2.6× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 69ms | 7.2× faster |
| bnpm | 152ms | 3.3× faster |
| deno | 171ms | 2.9× faster |
| pnpm | 174ms | 2.9× faster |
| bnpm (global store) | 197ms | 2.5× faster |
| aube | 286ms | 1.74× faster |
| yarn (zpm) | 327ms | 1.52× faster |
| upm | 382ms | 1.30× faster |
| vlt | 430ms | 1.16× faster |
| npm | 497ms | baseline |
| yarn (berry) | 795ms | 1.60× slower |
| yarn | 949ms | 1.91× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 106ms | 17.5× faster |
| bnpm (global store) | 132ms | 14.1× faster |
| bnpm | 145ms | 12.8× faster |
| deno | 739ms | 2.5× faster |
| aube | 831ms | 2.2× faster |
| vlt | 1.18s | 1.58× faster |
| yarn (zpm) | 1.34s | 1.39× faster |
| npm | 1.86s | baseline |
| upm | 2.38s | 1.28× slower |
| pnpm | 3.25s | 1.75× slower |
| yarn (berry) | 3.46s | 1.86× slower |
| yarn | 7.67s | 4.1× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm | 86ms | 12.8× faster |
| bnpm (global store) | 93ms | 11.9× faster |
| bun | 118ms | 9.3× faster |
| deno | 282ms | 3.9× faster |
| aube | 341ms | 3.2× faster |
| yarn (zpm) | 484ms | 2.3× faster |
| pnpm | 514ms | 2.1× faster |
| vlt | 878ms | 1.26× faster |
| upm | 970ms | 1.14× faster |
| npm | 1.1s | baseline |
| yarn (berry) | 1.76s | 1.60× slower |
| yarn | 2.44s | 2.2× slower |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 42ms | 13.9× faster |
| bnpm (global store) | 70ms | 8.4× faster |
| bnpm | 71ms | 8.4× faster |
| deno | 311ms | 1.90× faster |
| pnpm | 321ms | 1.84× faster |
| aube | 348ms | 1.70× faster |
| vlt | 477ms | 1.24× faster |
| upm | 538ms | 1.10× faster |
| npm | 591ms | baseline |
| yarn (zpm) | 651ms | 1.10× slower |
| yarn (berry) | 1.22s | 2.1× slower |
| yarn | 1.23s | 2.1× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 75ms | 8.8× faster |
| bnpm (global store) | 158ms | 4.2× faster |
| bnpm | 176ms | 3.7× faster |
| deno | 245ms | 2.7× faster |
| aube | 269ms | 2.5× faster |
| pnpm | 298ms | 2.2× faster |
| yarn (zpm) | 398ms | 1.65× faster |
| upm | 465ms | 1.42× faster |
| vlt | 599ms | 1.10× faster |
| npm | 659ms | baseline |
| yarn (berry) | 1.01s | 1.53× slower |
| yarn | 1.23s | 1.87× slower |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 67ms | 8.5× faster |
| pnpm | 151ms | 3.8× faster |
| deno | 173ms | 3.3× faster |
| bnpm | 175ms | 3.3× faster |
| bnpm (global store) | 194ms | 2.9× faster |
| aube | 239ms | 2.4× faster |
| upm | 283ms | 2.0× faster |
| yarn (zpm) | 342ms | 1.67× faster |
| vlt | 428ms | 1.33× faster |
| yarn | 510ms | 1.12× faster |
| npm | 570ms | baseline |
| yarn (berry) | 743ms | 1.30× slower |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 53ms | 10.4× faster |
| bnpm | 155ms | 3.6× faster |
| bnpm (global store) | 157ms | 3.5× faster |
| aube | 212ms | 2.6× faster |
| pnpm | 243ms | 2.3× faster |
| deno | 317ms | 1.75× faster |
| yarn (zpm) | 403ms | 1.37× faster |
| upm | 434ms | 1.28× faster |
| vlt | 481ms | 1.15× faster |
| npm | 554ms | baseline |
| yarn (berry) | 1.05s | 1.90× slower |
| yarn | 1.06s | 1.91× slower |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 0.069 | 0.106 | 0.118 | 0.042 | 0.075 | 0.067 | 0.053 |
| bnpm | 0.152 | 0.145 | 0.086 | 0.071 | 0.176 | 0.175 | 0.155 |
| bnpm (global store) | 0.197 | 0.132 | 0.093 | 0.07 | 0.158 | 0.194 | 0.157 |
| deno | 0.171 | 0.739 | 0.282 | 0.311 | 0.245 | 0.173 | 0.317 |
| aube | 0.286 | 0.831 | 0.341 | 0.348 | 0.269 | 0.239 | 0.212 |
| yarn (zpm) | 0.327 | 1.343 | 0.484 | 0.651 | 0.398 | 0.342 | 0.403 |
| vlt | 0.43 | 1.179 | 0.878 | 0.477 | 0.599 | 0.428 | 0.481 |
| pnpm | 0.174 | 3.254 | 0.514 | 0.321 | 0.298 | 0.151 | 0.243 |
| upm | 0.382 | 2.377 | 0.97 | 0.538 | 0.465 | 0.283 | 0.434 |
| npm | 0.497 | 1.863 | 1.103 | 0.591 | 0.659 | 0.57 | 0.554 |
| yarn (berry) | 0.795 | 3.459 | 1.76 | 1.223 | 1.009 | 0.743 | 1.051 |
| yarn | 0.949 | 7.665 | 2.437 | 1.234 | 1.233 | 0.51 | 1.057 |

## Per-package install time

Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.

### Per-package time by tool

Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.

| Tool | Per package | Against npm |
| --- | --- | --- |
| bun | 0.3ms | 9.1× faster |
| bnpm | 0.6ms | 3.8× faster |
| bnpm (global store) | 0.7ms | 3.5× faster |
| deno | 0.9ms | 2.8× faster |
| pnpm | 1.1ms | 2.3× faster |
| aube | 1.1ms | 2.2× faster |
| yarn (zpm) | 1.6ms | 1.58× faster |
| upm | 1.7ms | 1.46× faster |
| vlt | 2.0ms | 1.25× faster |
| npm | 2.5ms | baseline |
| yarn | 3.7ms | 1.51× slower |
| yarn (berry) | 3.7ms | 1.52× slower |

### Per-package time data

Milliseconds per installed package, per fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 0.25 | 0.06 | 0.07 | 0.12 | 0.16 | 1.10 | 0.12 |
| bnpm | 0.55 | 0.09 | 0.06 | 0.20 | 0.40 | 2.87 | 0.36 |
| bnpm (global store) | 0.71 | 0.08 | 0.07 | 0.20 | 0.36 | 3.19 | 0.36 |
| deno | 0.61 | 0.47 | 0.21 | 0.86 | 0.55 | 2.79 | 0.73 |
| aube | 1.03 | 0.51 | 0.25 | 0.98 | 0.60 | 3.92 | 0.49 |
| yarn (zpm) | 1.18 | 0.47 | 0.31 | 1.78 | 0.82 | 5.43 | 0.89 |
| vlt | 1.55 | 0.73 | 0.65 | 1.34 | 1.36 | 7.02 | 1.11 |
| pnpm | 0.62 | 1.81 | 0.38 | 0.90 | 0.67 | 2.48 | 0.56 |
| upm | 1.37 | 1.44 | 0.72 | 1.51 | 1.06 | 4.64 | 1.00 |
| npm | 1.79 | 0.99 | 0.75 | 1.62 | 1.46 | 9.35 | 1.21 |
| yarn (berry) | 2.87 | 1.81 | 1.28 | 3.36 | 2.25 | 12.18 | 2.36 |
| yarn | 3.39 | 4.15 | 1.75 | 3.36 | 2.73 | 8.23 | 2.35 |

## Install footprint

### Package count

Packages each tool installed, counted from the installed tree after the run.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 278 | 1697 | 1597 | 365 | 462 | 61 | 449 |
| bnpm | 278 | 1647 | 1343 | 357 | 438 | 61 | 436 |
| bnpm (global store) | 278 | 1647 | 1343 | 357 | 438 | 61 | 436 |
| deno | 281 | 1568 | 1340 | 361 | 449 | 62 | 433 |
| aube | 278 | 1631 | 1344 | 357 | 449 | 61 | 432 |
| yarn (zpm) | 277 | 2869 | 1554 | 365 | 486 | 63 | 452 |
| vlt | 278 | 1608 | 1347 | 357 | 440 | 61 | 433 |
| pnpm | 278 | 1796 | 1343 | 357 | 448 | 61 | 434 |
| upm | 278 | 1648 | 1354 | 357 | 439 | 61 | 436 |
| npm | 278 | 1885 | 1463 | 365 | 452 | 61 | 457 |
| yarn (berry) | 277 | 1908 | 1375 | 364 | 449 | 61 | 446 |
| yarn | 280 | 1846 | 1392 | 367 | 452 | 62 | 450 |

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

