---
title: "Package managers — vltpkg/benchmarks with bnpm (fixes applied to bnpm only)"
scenario: "average"
---

1. [vltpkg/benchmarks with bnpm (fixes applied to bnpm only)](README.md)
2. Package managers
3. average

average

- derived
- mean of 13 scenarios

# `bnpm` is fastest at 578ms.

The baseline, npm, did not complete every fixture here, so no figure is relative to it.

Every tool across all of this benchmark's scenarios at once.

Mean install time across 7 fixtures, averaged over 13 scenarios, from the run of 2026-12-29 on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).

Mean of: clean, cache, lockfile, node_modules, cache+lockfile, cache+node_modules, lockfile+node_modules, cache+lockfile+node_modules, ci, add-singleton, remove-singleton, add-overlap, remove-overlap.

- Run: 2026-12-29, one run (no trend window).
- Measured: mean install time across 7 fixtures, averaged over 13 scenarios (derived, not measured), on AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04).
- Filters in effect:
  - fixture: all (astro, babylon, large, next, nuxt, svelte, vue)
  - hidden tools: none
  - excluded runs: none

**Fastest mean install**: 578ms

bnpm

**Against npm**: —

npm did not complete every fixture

**Fixtures won**: 7 / 7

where bnpm was fastest outright

**Spread**: 10.0×

between the slowest and fastest tools that completed every fixture

Disclosure. this run was set up by bnpm's author, and bnpm is one of the tools it measures. The suite is vlt's own (vltpkg/benchmarks at 23314b3) with bnpm added the way upm is; every result file is in bench/vlt/results.

## Leaderboard

Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bnpm | bnpm | 0.578 | 50.8% | — | 7/7 | 0.3.1 @ 54244c3 (mixed, see caveats) |
| 2 | bun | bun | 0.65 | 32.5% | — | 7/7 | 1.5.0 |
| 3 | deno | deno | 0.839 | 15.3% | — | 7/7 | 2.9.10 |
| 4 | aube | aube | 0.904 | 38.4% | — | 7/7 | 2.14.0 |
| 5 | pnpm | pnpm | 1.133 | 18.2% | — | 7/7 | 12.31.0 |
| 6 | upm | upm | 1.268 | 7.4% | — | 7/7 | 1.5.1 |
| 7 | vlt | vlt | 1.343 | 9.3% | — | 7/7 | 1.10.1 |
| 8 | yarn (zpm) | zpm | 2.179 | 30.7% | — | 7/7 | 6.0.0-rc.25 |
| 9 | yarn (berry) | berry | 5.812 | 3.7% | — | 7/7 | 4.19.0 |

Partial (did not complete every fixture, so not ranked):

| Tool | Mean (s) | Fixtures |
| --- | --- | --- |
| npm | 3.208 | 6/7 |
| yarn | 6.344 | 5/7 |

## Install time

### Total install time by tool

Mean across all 7 fixtures, fastest first; only tools that completed every fixture.

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm | 578ms | — |
| bun | 650ms | — |
| deno | 839ms | — |
| aube | 904ms | — |
| pnpm | 1.13s | — |
| upm | 1.27s | — |
| vlt | 1.34s | — |
| yarn (zpm) | 2.18s | — |
| yarn (berry) | 5.81s | — |

### Total install time by fixture

Each fixture's tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.

#### Astro

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm | 143ms | 16.0× faster |
| bun | 166ms | 13.8× faster |
| deno | 321ms | 7.1× faster |
| pnpm | 345ms | 6.6× faster |
| aube | 349ms | 6.6× faster |
| yarn (zpm) | 425ms | 5.4× faster |
| upm | 548ms | 4.2× faster |
| vlt | 647ms | 3.5× faster |
| yarn (berry) | 1.98s | 1.15× faster |
| npm | 2.29s | baseline |
| yarn | 4.18s | 1.83× slower |

#### Babylon.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm | 2.88s | — |
| deno | 3.04s | — |
| bun | 3.17s | — |
| aube | 3.71s | — |
| vlt | 4.21s | — |
| upm | 4.43s | — |
| pnpm | 4.87s | — |
| yarn (zpm) | 10.7s | — |
| yarn (berry) | 21.1s | — |
| npm | DNF (exit 1) | — |
| yarn | DNF (exit 1) | — |

#### Large

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm | 379ms | 15.3× faster |
| bun | 425ms | 13.7× faster |
| deno | 689ms | 8.4× faster |
| aube | 794ms | 7.3× faster |
| pnpm | 900ms | 6.4× faster |
| yarn (zpm) | 1.26s | 4.6× faster |
| upm | 1.46s | 4.0× faster |
| vlt | 1.6s | 3.6× faster |
| yarn (berry) | 5.38s | 1.08× faster |
| npm | 5.8s | baseline |
| yarn | 11.9s | 2.1× slower |

#### Next.js

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm | 221ms | 16.2× faster |
| bun | 297ms | 12.1× faster |
| aube | 399ms | 9.0× faster |
| pnpm | 664ms | 5.4× faster |
| deno | 730ms | 4.9× faster |
| upm | 819ms | 4.4× faster |
| vlt | 851ms | 4.2× faster |
| yarn (zpm) | 1.16s | 3.1× faster |
| npm | 3.58s | baseline |
| yarn (berry) | 4.8s | 1.34× slower |
| yarn | 8.82s | 2.5× slower |

#### Nuxt

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm | 171ms | 18.0× faster |
| bun | 188ms | 16.4× faster |
| deno | 397ms | 7.8× faster |
| aube | 428ms | 7.2× faster |
| pnpm | 436ms | 7.1× faster |
| yarn (zpm) | 599ms | 5.2× faster |
| upm | 650ms | 4.7× faster |
| vlt | 831ms | 3.7× faster |
| yarn (berry) | 2.68s | 1.15× faster |
| npm | 3.09s | baseline |
| yarn | DNF (exit 1) | — |

#### Svelte

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm | 75ms | 14.1× faster |
| bun | 81ms | 13.1× faster |
| deno | 186ms | 5.7× faster |
| pnpm | 199ms | 5.3× faster |
| aube | 208ms | 5.1× faster |
| upm | 271ms | 3.9× faster |
| yarn (zpm) | 363ms | 2.9× faster |
| vlt | 375ms | 2.8× faster |
| npm | 1.06s | baseline |
| yarn (berry) | 1.31s | 1.23× slower |
| yarn | 1.53s | 1.44× slower |

#### Vue

| Tool | Time | Against npm |
| --- | --- | --- |
| bnpm | 181ms | 19.0× faster |
| bun | 223ms | 15.3× faster |
| aube | 445ms | 7.7× faster |
| deno | 502ms | 6.8× faster |
| pnpm | 519ms | 6.6× faster |
| upm | 692ms | 5.0× faster |
| yarn (zpm) | 789ms | 4.3× faster |
| vlt | 889ms | 3.9× faster |
| yarn (berry) | 3.41s | 1.00× faster |
| npm | 3.43s | baseline |
| yarn | 5.27s | 1.54× slower |

### Total install time data

Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.

| Tool | Astro | Babylon.js | Large | Next.js | Nuxt | Svelte | Vue |
| --- | --- | --- | --- | --- | --- | --- | --- |
| bnpm | 0.143 | 2.879 | 0.379 | 0.221 | 0.171 | 0.075 | 0.181 |
| bun | 0.166 | 3.169 | 0.425 | 0.297 | 0.188 | 0.081 | 0.223 |
| deno | 0.321 | 3.045 | 0.689 | 0.73 | 0.397 | 0.186 | 0.502 |
| aube | 0.349 | 3.706 | 0.794 | 0.399 | 0.428 | 0.208 | 0.445 |
| pnpm | 0.345 | 4.87 | 0.9 | 0.664 | 0.436 | 0.199 | 0.519 |
| upm | 0.548 | 4.435 | 1.46 | 0.819 | 0.65 | 0.271 | 0.692 |
| vlt | 0.647 | 4.211 | 1.597 | 0.851 | 0.831 | 0.375 | 0.889 |
| yarn (zpm) | 0.425 | 10.659 | 1.265 | 1.157 | 0.599 | 0.363 | 0.789 |
| yarn (berry) | 1.981 | 21.135 | 5.38 | 4.796 | 2.676 | 1.306 | 3.412 |
| npm | 2.287 | DNF | 5.802 | 3.582 | 3.088 | 1.061 | 3.429 |
| yarn | 4.185 | DNF | 11.917 | 8.819 | DNF | 1.527 | 5.273 |

#### DNF

- npm: Babylon.js (exit 1)
- yarn: Babylon.js (exit 1), Nuxt (exit 1)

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

