---
title: "Package managers — vltpkg/benchmarks with bnpm (fixes applied to bnpm only)"
scenario: "add-overlap"
---

1. [vltpkg/benchmarks with bnpm (fixes applied to bnpm only)](README.md)
2. Package managers
3. add-overlap

add-overlap

# `bun` is fastest at 94ms, 9.3× faster than `npm`.

Add one never-before-fetched package whose own dependencies are mostly already in the project's graph, so the tool must resolve and dedupe against what is installed.

Mean install time across 7 fixtures, from the run of 2026-12-29 on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

- Run: 2026-12-29, one run (no trend window).
- Measured: mean install time across 7 fixtures, on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 94ms

bun

**Against npm**: 9.3×

faster, on the mean

**Fixtures won**: 6 / 7

where bun was fastest outright

**Spread**: 25.5×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added the way upm is; every result file is in bench/vlt/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bun | bun | 0.094 | 31.2% | 9.3× faster | 7/7 | 1.5.0 |
| 2 | bnpm | bnpm | 0.165 | 25.8% | 5.3× faster | 7/7 | 0.3.1 @ 54244c3 (mixed, see caveats) |
| 3 | deno | deno | 0.37 | 28.7% | 2.4× faster | 7/7 | 2.9.10 |
| 4 | aube | aube | 0.406 | 27.5% | 2.2× faster | 7/7 | 2.14.0 |
| 5 | vlt | vlt | 0.695 | 4.5% | 1.26× faster | 7/7 | 1.10.1 |
| 6 | yarn (zpm) | zpm | 0.704 | 111.3% | 1.25× faster | 7/7 | 6.0.0-rc.25 |
| 7 | upm | upm | 0.849 | 8.9% | 1.03× faster | 7/7 | 1.5.1 |
| 8 | pnpm | pnpm | 0.872 | 11.0% | 1.00× faster | 7/7 | 12.31.0 |
| 9 | npm | npm | 0.877 | 3.5% | baseline | 7/7 | 12.2.3 |
| 10 | yarn (berry) | berry | 1.545 | 1.4% | 1.76× slower | 7/7 | 4.19.0 |
| 11 | yarn | yarn | 2.402 | 2.8% | 2.7× slower | 7/7 | 1.22.22 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 94ms | 9.3× faster |
| bnpm | 165ms | 5.3× faster |
| deno | 370ms | 2.4× faster |
| aube | 406ms | 2.2× faster |
| vlt | 695ms | 1.26× faster |
| yarn (zpm) | 704ms | 1.25× faster |
| upm | 849ms | 1.03× faster |
| pnpm | 872ms | 1.00× faster |
| npm | 877ms | baseline |
| yarn (berry) | 1.54s | 1.76× slower |
| yarn | 2.4s | 2.7× slower |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 71ms | 7.4× faster |
| bnpm | 169ms | 3.1× faster |
| pnpm | 182ms | 2.9× faster |
| deno | 183ms | 2.9× faster |
| aube | 300ms | 1.76× faster |
| yarn (zpm) | 322ms | 1.64× faster |
| upm | 396ms | 1.33× faster |
| vlt | 426ms | 1.24× faster |
| npm | 527ms | baseline |
| yarn (berry) | 813ms | 1.54× slower |
| yarn | 933ms | 1.77× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm | 186ms | 12.3× faster |
| bun | 194ms | 11.8× faster |
| deno | 966ms | 2.4× faster |
| aube | 983ms | 2.3× faster |
| vlt | 1.53s | 1.50× faster |
| npm | 2.29s | baseline |
| yarn (zpm) | 2.52s | 1.10× slower |
| upm | 2.8s | 1.22× slower |
| yarn (berry) | 4.21s | 1.84× slower |
| pnpm | 4.32s | 1.88× slower |
| yarn | 9.29s | 4.1× slower |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 79ms | 12.9× faster |
| bnpm | 107ms | 9.5× faster |
| deno | 292ms | 3.5× faster |
| aube | 466ms | 2.2× faster |
| pnpm | 523ms | 1.95× faster |
| yarn (zpm) | 544ms | 1.87× faster |
| vlt | 901ms | 1.13× faster |
| npm | 1.02s | baseline |
| upm | 1.02s | 1.00× slower |
| yarn (berry) | 1.79s | 1.76× slower |
| yarn | 2.52s | 2.5× slower |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 53ms | 10.4× faster |
| bnpm | 78ms | 7.1× faster |
| deno | 301ms | 1.83× faster |
| pnpm | 304ms | 1.81× faster |
| aube | 312ms | 1.77× faster |
| yarn (zpm) | 420ms | 1.31× faster |
| vlt | 447ms | 1.23× faster |
| upm | 502ms | 1.10× faster |
| npm | 551ms | baseline |
| yarn (berry) | 1.15s | 2.1× slower |
| yarn | 1.15s | 2.1× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 93ms | 6.7× faster |
| bnpm | 194ms | 3.2× faster |
| aube | 257ms | 2.4× faster |
| deno | 297ms | 2.1× faster |
| pnpm | 298ms | 2.1× faster |
| yarn (zpm) | 406ms | 1.53× faster |
| upm | 490ms | 1.27× faster |
| vlt | 597ms | 1.04× faster |
| npm | 623ms | baseline |
| yarn (berry) | 999ms | 1.61× slower |
| yarn | 1.24s | 2.00× slower |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 97ms | 5.4× faster |
| pnpm | 198ms | 2.6× faster |
| bnpm | 206ms | 2.5× faster |
| deno | 221ms | 2.4× faster |
| aube | 272ms | 1.92× faster |
| upm | 283ms | 1.84× faster |
| yarn (zpm) | 305ms | 1.71× faster |
| vlt | 416ms | 1.25× faster |
| yarn | 508ms | 1.03× faster |
| npm | 521ms | baseline |
| yarn (berry) | 711ms | 1.36× slower |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bun | 73ms | 8.2× faster |
| bnpm | 218ms | 2.8× faster |
| aube | 250ms | 2.4× faster |
| pnpm | 282ms | 2.1× faster |
| deno | 327ms | 1.84× faster |
| yarn (zpm) | 409ms | 1.48× faster |
| upm | 454ms | 1.33× faster |
| vlt | 550ms | 1.10× faster |
| npm | 603ms | baseline |
| yarn (berry) | 1.14s | 1.89× slower |
| yarn | 1.17s | 1.95× slower |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 0.071 | 0.194 | 0.079 | 0.053 | 0.093 | 0.097 | 0.073 |
| bnpm | 0.169 | 0.186 | 0.107 | 0.078 | 0.194 | 0.206 | 0.218 |
| deno | 0.183 | 0.966 | 0.292 | 0.301 | 0.297 | 0.221 | 0.327 |
| aube | 0.3 | 0.983 | 0.466 | 0.312 | 0.257 | 0.272 | 0.25 |
| vlt | 0.426 | 1.53 | 0.901 | 0.447 | 0.597 | 0.416 | 0.55 |
| yarn (zpm) | 0.322 | 2.52 | 0.544 | 0.42 | 0.406 | 0.305 | 0.409 |
| upm | 0.396 | 2.8 | 1.018 | 0.502 | 0.49 | 0.283 | 0.454 |
| pnpm | 0.182 | 4.319 | 0.523 | 0.304 | 0.298 | 0.198 | 0.282 |
| npm | 0.527 | 2.293 | 1.017 | 0.551 | 0.623 | 0.521 | 0.603 |
| yarn (berry) | 0.813 | 4.213 | 1.787 | 1.149 | 0.999 | 0.711 | 1.14 |
| yarn | 0.933 | 9.286 | 2.516 | 1.154 | 1.243 | 0.508 | 1.175 |

## Per-package install time

Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.

### Per-package time by tool

Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.

| Tool | Per package | Against npm |
| --- | --- | --- |
| bun | 0.4ms | 6.6× faster |
| bnpm | 0.8ms | 3.1× faster |
| deno | 1.0ms | 2.3× faster |
| aube | 1.2ms | 1.95× faster |
| pnpm | 1.3ms | 1.87× faster |
| yarn (zpm) | 1.4ms | 1.64× faster |
| upm | 1.7ms | 1.37× faster |
| vlt | 2.0ms | 1.20× faster |
| npm | 2.4ms | baseline |
| yarn (berry) | 3.7ms | 1.57× slower |
| yarn | 3.8ms | 1.62× slower |

### Per-package time data

Milliseconds per installed package, per fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 0.26 | 0.11 | 0.05 | 0.15 | 0.20 | 1.59 | 0.16 |
| bnpm | 0.61 | 0.11 | 0.08 | 0.22 | 0.44 | 3.37 | 0.50 |
| deno | 0.65 | 0.62 | 0.22 | 0.83 | 0.66 | 3.56 | 0.76 |
| aube | 1.08 | 0.60 | 0.35 | 0.87 | 0.57 | 4.46 | 0.58 |
| vlt | 1.53 | 0.95 | 0.67 | 1.25 | 1.36 | 6.82 | 1.27 |
| yarn (zpm) | 1.16 | 0.88 | 0.35 | 1.15 | 0.84 | 4.83 | 0.90 |
| upm | 1.42 | 1.70 | 0.75 | 1.41 | 1.12 | 4.65 | 1.04 |
| pnpm | 0.66 | 2.40 | 0.39 | 0.85 | 0.67 | 3.24 | 0.65 |
| npm | 1.90 | 1.22 | 0.70 | 1.51 | 1.38 | 8.54 | 1.32 |
| yarn (berry) | 2.94 | 2.21 | 1.30 | 3.16 | 2.23 | 11.65 | 2.56 |
| yarn | 3.33 | 5.03 | 1.81 | 3.14 | 2.75 | 8.20 | 2.61 |

## Install footprint

### Package count

Packages each tool installed, counted from the installed tree after the run.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bun | 278 | 1697 | 1597 | 365 | 462 | 61 | 449 |
| bnpm | 278 | 1636 | 1343 | 357 | 438 | 61 | 436 |
| deno | 281 | 1568 | 1340 | 361 | 449 | 62 | 433 |
| aube | 278 | 1631 | 1344 | 357 | 449 | 61 | 432 |
| vlt | 278 | 1608 | 1347 | 357 | 440 | 61 | 433 |
| yarn (zpm) | 277 | 2869 | 1554 | 365 | 486 | 63 | 452 |
| upm | 278 | 1648 | 1354 | 357 | 439 | 61 | 436 |
| pnpm | 278 | 1796 | 1343 | 357 | 448 | 61 | 434 |
| npm | 278 | 1885 | 1463 | 365 | 452 | 61 | 457 |
| yarn (berry) | 277 | 1908 | 1375 | 364 | 449 | 61 | 446 |
| yarn | 280 | 1846 | 1392 | 367 | 452 | 62 | 450 |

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

