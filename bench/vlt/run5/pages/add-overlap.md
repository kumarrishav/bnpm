---
title: "Package managers — vltpkg/benchmarks with bnpm 0.4.4"
scenario: "add-overlap"
---

1. [vltpkg/benchmarks with bnpm 0.4.4](README.md)
2. Package managers
3. add-overlap

add-overlap

# `bun` is fastest at 64ms, 13.4× faster than `npm`.

Add one never-before-fetched package whose own dependencies are mostly already in the project's graph, so the tool must resolve and dedupe against what is installed.

Mean install time across 7 fixtures, from the run of 2027-01-02 (run 5) on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

- Run: 2027-01-02 (run 5), one run (no trend window).
- Measured: mean install time across 7 fixtures, on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 64ms

bun

**Against npm**: 13.4×

faster, on the mean

**Fixtures won**: 7 / 7

where bun was fastest outright

**Spread**: 35.4×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added twice: its default layout (bnpm) and its opt-in global store (bnpm (global store), the same binary with --global-store); every result file is in bench/vlt/run5/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bun | bun | 0.064 | 9.0% | 13.4× faster | 7/7 | 1.5.0 |
| 2 | bnpm | bnpm | 0.078 | 9.1% | 11.0× faster | 7/7 | 0.4.4 (Blood 0.0.30) |
| 3 | bnpm (global store) | bnpmgvs | 0.095 | 25.0% | 9.1× faster | 7/7 | 0.4.4, --global-store |
| 4 | deno | deno | 0.325 | 21.1% | 2.7× faster | 7/7 | 2.9.10 |
| 5 | aube | aube | 0.4 | 39.4% | 2.2× faster | 7/7 | 2.14.0 |
| 6 | yarn (zpm) | zpm | 0.579 | 9.7% | 1.49× faster | 7/7 | 6.0.0-rc.20 |
| 7 | vlt | vlt | 0.657 | 3.9% | 1.31× faster | 7/7 | 1.10.1 |
| 8 | pnpm | pnpm | 0.744 | 19.2% | 1.16× faster | 7/7 | 12.31.0 |
| 9 | upm | upm | 0.786 | 5.1% | 1.10× faster | 7/7 | 1.5.1 |
| 10 | npm | npm | 0.862 | 2.4% | baseline | 7/7 | 12.2.3 |
| 11 | yarn (berry) | berry | 1.486 | 3.2% | 1.72× slower | 7/7 | 4.19.0 |
| 12 | yarn | yarn | 2.276 | 2.9% | 2.6× slower | 7/7 | 1.22.22 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 64ms | 13.4× faster |
| bnpm | 78ms | 11.0× faster |
| bnpm (global store) | 95ms | 9.1× faster |
| deno | 325ms | 2.7× faster |
| aube | 400ms | 2.2× faster |
| yarn (zpm) | 579ms | 1.49× faster |
| vlt | 657ms | 1.31× faster |
| pnpm | 744ms | 1.16× faster |
| upm | 786ms | 1.10× faster |
| npm | 862ms | baseline |
| yarn (berry) | 1.49s | 1.72× slower |
| yarn | 2.28s | 2.6× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 47ms | 10.7× faster |
| bnpm | 57ms | 8.8× faster |
| bnpm (global store) | 57ms | 8.8× faster |
| pnpm | 167ms | 3.0× faster |
| deno | 169ms | 3.0× faster |
| aube | 282ms | 1.78× faster |
| upm | 359ms | 1.39× faster |
| yarn (zpm) | 377ms | 1.33× faster |
| vlt | 410ms | 1.22× faster |
| npm | 501ms | baseline |
| yarn (berry) | 732ms | 1.46× slower |
| yarn | 890ms | 1.78× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 104ms | 18.8× faster |
| bnpm | 145ms | 13.5× faster |
| bnpm (global store) | 248ms | 7.9× faster |
| deno | 739ms | 2.6× faster |
| aube | 1.02s | 1.92× faster |
| vlt | 1.27s | 1.54× faster |
| yarn (zpm) | 1.46s | 1.34× faster |
| npm | 1.96s | baseline |
| upm | 2.38s | 1.22× slower |
| pnpm | 3.43s | 1.76× slower |
| yarn (berry) | 3.63s | 1.86× slower |
| yarn | 8.35s | 4.3× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 75ms | 16.1× faster |
| bnpm | 80ms | 15.0× faster |
| bnpm (global store) | 83ms | 14.5× faster |
| deno | 284ms | 4.2× faster |
| aube | 428ms | 2.8× faster |
| yarn (zpm) | 459ms | 2.6× faster |
| pnpm | 545ms | 2.2× faster |
| vlt | 929ms | 1.29× faster |
| upm | 1.04s | 1.15× faster |
| npm | 1.2s | baseline |
| yarn (berry) | 1.9s | 1.58× slower |
| yarn | 2.59s | 2.2× slower |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 44ms | 13.1× faster |
| bnpm (global store) | 51ms | 11.4× faster |
| bnpm | 53ms | 11.0× faster |
| aube | 275ms | 2.1× faster |
| pnpm | 326ms | 1.78× faster |
| deno | 348ms | 1.66× faster |
| vlt | 457ms | 1.27× faster |
| upm | 509ms | 1.14× faster |
| npm | 579ms | baseline |
| yarn (zpm) | 654ms | 1.13× slower |
| yarn (berry) | 1.18s | 2.0× slower |
| yarn | 1.18s | 2.0× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 55ms | 11.4× faster |
| bnpm (global store) | 59ms | 10.8× faster |
| bnpm | 74ms | 8.5× faster |
| deno | 254ms | 2.5× faster |
| pnpm | 288ms | 2.2× faster |
| aube | 331ms | 1.91× faster |
| yarn (zpm) | 399ms | 1.58× faster |
| upm | 432ms | 1.47× faster |
| vlt | 549ms | 1.15× faster |
| npm | 633ms | baseline |
| yarn (berry) | 1.04s | 1.64× slower |
| yarn | 1.21s | 1.91× slower |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 67ms | 7.8× faster |
| bnpm | 70ms | 7.4× faster |
| bnpm (global store) | 103ms | 5.0× faster |
| pnpm | 136ms | 3.8× faster |
| deno | 165ms | 3.1× faster |
| aube | 236ms | 2.2× faster |
| yarn (zpm) | 290ms | 1.79× faster |
| upm | 295ms | 1.76× faster |
| vlt | 395ms | 1.31× faster |
| yarn | 488ms | 1.06× faster |
| npm | 519ms | baseline |
| yarn (berry) | 726ms | 1.40× slower |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 59ms | 10.9× faster |
| bnpm (global store) | 62ms | 10.5× faster |
| bnpm | 67ms | 9.7× faster |
| aube | 228ms | 2.8× faster |
| deno | 311ms | 2.1× faster |
| pnpm | 314ms | 2.1× faster |
| yarn (zpm) | 416ms | 1.56× faster |
| upm | 485ms | 1.34× faster |
| vlt | 586ms | 1.11× faster |
| npm | 648ms | baseline |
| yarn (berry) | 1.2s | 1.85× slower |
| yarn | 1.22s | 1.88× slower |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 0.047 | 0.104 | 0.075 | 0.044 | 0.055 | 0.067 | 0.059 |
| bnpm | 0.057 | 0.145 | 0.08 | 0.053 | 0.074 | 0.07 | 0.067 |
| bnpm (global store) | 0.057 | 0.248 | 0.083 | 0.051 | 0.059 | 0.103 | 0.062 |
| deno | 0.169 | 0.739 | 0.284 | 0.348 | 0.254 | 0.165 | 0.311 |
| aube | 0.282 | 1.021 | 0.428 | 0.275 | 0.331 | 0.236 | 0.228 |
| yarn (zpm) | 0.377 | 1.457 | 0.459 | 0.654 | 0.399 | 0.29 | 0.416 |
| vlt | 0.41 | 1.271 | 0.929 | 0.457 | 0.549 | 0.395 | 0.586 |
| pnpm | 0.167 | 3.433 | 0.545 | 0.326 | 0.288 | 0.136 | 0.314 |
| upm | 0.359 | 2.381 | 1.042 | 0.509 | 0.432 | 0.295 | 0.485 |
| npm | 0.501 | 1.955 | 1.202 | 0.579 | 0.633 | 0.519 | 0.648 |
| yarn (berry) | 0.732 | 3.633 | 1.895 | 1.182 | 1.036 | 0.726 | 1.202 |
| yarn | 0.89 | 8.351 | 2.591 | 1.184 | 1.211 | 0.488 | 1.22 |

## Per-package install time

Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.

### Per-package time by tool

Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.

| Tool | Per package | Against npm |
| --- | --- | --- |
| bun | 0.3ms | 9.5× faster |
| bnpm | 0.3ms | 8.4× faster |
| bnpm (global store) | 0.4ms | 6.5× faster |
| deno | 0.9ms | 2.7× faster |
| pnpm | 1.1ms | 2.2× faster |
| aube | 1.1ms | 2.1× faster |
| yarn (zpm) | 1.5ms | 1.61× faster |
| upm | 1.7ms | 1.40× faster |
| vlt | 1.9ms | 1.24× faster |
| npm | 2.4ms | baseline |
| yarn | 3.8ms | 1.56× slower |
| yarn (berry) | 3.8ms | 1.57× slower |

### Per-package time data

Milliseconds per installed package, per fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 0.17 | 0.06 | 0.05 | 0.12 | 0.12 | 1.13 | 0.13 |
| bnpm | 0.20 | 0.08 | 0.06 | 0.15 | 0.17 | 1.19 | 0.15 |
| bnpm (global store) | 0.21 | 0.14 | 0.06 | 0.14 | 0.13 | 1.75 | 0.14 |
| deno | 0.60 | 0.47 | 0.21 | 0.97 | 0.57 | 2.76 | 0.72 |
| aube | 1.02 | 0.63 | 0.32 | 0.77 | 0.74 | 4.00 | 0.53 |
| yarn (zpm) | 1.36 | 0.51 | 0.30 | 1.79 | 0.82 | 4.76 | 0.92 |
| vlt | 1.47 | 0.79 | 0.69 | 1.28 | 1.25 | 6.70 | 1.36 |
| pnpm | 0.60 | 1.91 | 0.41 | 0.91 | 0.64 | 2.30 | 0.73 |
| upm | 1.29 | 1.44 | 0.77 | 1.43 | 0.99 | 4.99 | 1.12 |
| npm | 1.80 | 1.04 | 0.82 | 1.59 | 1.40 | 8.79 | 1.43 |
| yarn (berry) | 2.64 | 1.90 | 1.38 | 3.25 | 2.31 | 12.31 | 2.69 |
| yarn | 3.18 | 4.52 | 1.86 | 3.23 | 2.68 | 8.14 | 2.70 |

## Install footprint

### Package count

Packages each tool installed, counted from the installed tree after the run.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 278 | 1697 | 1597 | 365 | 462 | 59 | 448 |
| bnpm | 278 | 1732 | 1343 | 357 | 438 | 59 | 434 |
| bnpm (global store) | 278 | 1732 | 1343 | 357 | 438 | 59 | 434 |
| deno | 281 | 1568 | 1340 | 361 | 448 | 60 | 431 |
| aube | 278 | 1631 | 1344 | 357 | 448 | 59 | 430 |
| yarn (zpm) | 277 | 2874 | 1554 | 365 | 485 | 61 | 451 |
| vlt | 278 | 1608 | 1347 | 357 | 440 | 59 | 431 |
| pnpm | 278 | 1797 | 1343 | 357 | 447 | 59 | 432 |
| upm | 278 | 1649 | 1354 | 357 | 438 | 59 | 434 |
| npm | 278 | 1886 | 1463 | 365 | 452 | 59 | 454 |
| yarn (berry) | 277 | 1910 | 1375 | 364 | 448 | 59 | 447 |
| yarn | 280 | 1848 | 1392 | 367 | 452 | 60 | 451 |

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

