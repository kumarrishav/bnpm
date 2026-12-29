# bnpm on vlt's package-manager benchmark

> **Run 2 is in [`run2/`](run2/README.md):** bnpm 0.3.3 with every fix below, plus a bnpm (global store) row. It has the best and second-best averages (0.315 s and 0.494 s, Bun 0.649 s) and no failed runs. This page is run 1.

vlt's benchmark suite ([vltpkg/benchmarks](https://github.com/vltpkg/benchmarks), published at
[benchmarks.vlt.io](https://benchmarks.vlt.io/package-managers/average)) run with bnpm added as
one more tool, everything else as vlt runs it: the same seven fixtures, the same 13
package-manager scenarios, the same hyperfine settings, cleanup between runs and package
counting, and the same arithmetic for the published "average". The pages in [`main/`](main/)
and [`with-fixes/`](with-fixes/) follow the site's own Markdown pages section by section, so
they can be read side by side with benchmarks.vlt.io.

Run: 2026-12-29, 10 AWS EC2 m7i-flex.large machines (2 vCPU, 8 GB, x86-64, Ubuntu 24.04), one
fixture or part of one per machine. Tools as vlt's `setup.sh` installs them that day: npm 12.2.3,
pnpm 12.31.0, Bun 1.5.0, Deno 2.9.10, vlt 1.10.1, Aube 2.14.0, upm 1.5.1, Yarn 1.22.22, Yarn 4.19.0,
Yarn 6.0.0-rc.25; bnpm built from source.

## Results

### As measured (bnpm c44f8b4): [`main/average.md`](main/average.md)

By vlt's rules a tool that fails any run on a fixture is not ranked. bnpm failed every
Babylon.js scenario at this commit (two workspace bugs, below), so it is partial here; npm and
Yarn 1 also failed runs (npm on Babylon.js clean, Yarn 1 with TLS errors on Babylon.js
node_modules and Nuxt clean) and are partial too.

| # | Tool | Key | Mean (s) | ±RSD | Against npm | Fixtures | Version |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | bun | bun | 0.65 | 32.5% | — | 7/7 | 1.5.0 |
| 2 | deno | deno | 0.839 | 15.3% | — | 7/7 | 2.9.10 |
| 3 | aube | aube | 0.904 | 38.4% | — | 7/7 | 2.14.0 |
| 4 | pnpm | pnpm | 1.133 | 18.2% | — | 7/7 | 12.31.0 |
| 5 | upm | upm | 1.268 | 7.4% | — | 7/7 | 1.5.1 |
| 6 | vlt | vlt | 1.343 | 9.3% | — | 7/7 | 1.10.1 |
| 7 | yarn (zpm) | zpm | 2.179 | 30.7% | — | 7/7 | 6.0.0-rc.25 |
| 8 | yarn (berry) | berry | 5.812 | 3.7% | — | 7/7 | 4.19.0 |


Partial (did not complete every fixture, so not ranked):

| Tool | Mean (s) | Fixtures |
| --- | --- | --- |
| bnpm | 0.274 | 6/7 |
| npm | 3.208 | 6/7 |
| yarn | 6.344 | 5/7 |

On the six fixtures it completed, bnpm averages **274 ms, second to Bun (230 ms)** and ahead of
Aube (437 ms), Deno (471 ms) and pnpm (511 ms). It is fastest in 24 of the 91 fixture/scenario
cells (Bun 45, Aube 11, pnpm 6, Deno 3, upm 2).

### With the fixes this run found (bnpm 54244c3): [`with-fixes/average.md`](with-fixes/average.md)

The run found three problems in bnpm. Two are fixed on this branch:

1. **Workspaces** (6df63ef). Babylon.js lists its 86 packages as `packages/**/*`, and bnpm only
   expanded one level (`packages/*`), so it found no members; and a member depending on another
   by plain range (`"@dev/core": "^1.0.0"`) went to the registry (404) instead of linking it, as
   npm does. Both fixed: workspace patterns are globbed like npm and pnpm, and a member is
   linked when its version satisfies the range (a range it misses still comes from the
   registry, as `babylonjs-gltf2interface@^6` does here).
2. **Hidden lockfile** (54244c3). In the `node_modules` scenario (node_modules present, no
   lockfile, no cache) bnpm resolved everything again. npm and pnpm read the lockfile copy they
   keep inside node_modules; bnpm now does the same with `node_modules/.bnpm/.state`.

Machine m9 re-ran all 13 Babylon.js scenarios and m10 re-ran `node_modules` on the other six
fixtures with bnpm at 54244c3, next to the tools that do well there as calibration. This view is
the main run with only bnpm's cells replaced by those runs:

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

bnpm then has the best average on all seven fixtures (next 221 ms vs Bun 297 ms; astro 143 vs
166; vue 181 vs 223; svelte 75 vs 81; nuxt 171 vs 188; large 379 vs 425; Babylon.js 2.88 s vs
Deno 3.05 s and Bun 3.17 s) and is fastest in 33 of 91 cells (Bun 43, Aube 11, upm 2, pnpm 2).

**Is m9/m10 a faster machine?** Slightly. The calibration tools took 5.5% less time there than
in the main run across 69 shared cells (3.7% on Babylon.js; per tool: Bun 0.945, Aube 0.961,
pnpm 0.941, Deno 0.930, upm 0.925; [`results/calibration.json`](results/calibration.json)).
Slowing bnpm's substituted numbers by those factors moves its average from 0.578 s to 0.59 s:
still first, about 10% ahead of Bun.

#### Babylon.js, bnpm 54244c3 (m9) with calibration

| Scenario | bnpm (m9) | bun (m9) | aube (m9) | pnpm (m9) | bun (main) | aube (main) | pnpm (main) |
|---|---|---|---|---|---|---|---|
| clean | 8.98 s | 10.3 s | 15.8 s | 18.1 s | 11.8 s | 15.6 s | 18.0 s |
| cache | 3.69 s | 5.06 s | 2.40 s | 5.11 s | 4.95 s | 2.70 s | 5.33 s |
| lockfile | 7.15 s | 9.06 s | 9.24 s | 14.8 s | 8.89 s | 8.93 s | 14.9 s |
| node_modules | 4.55 s | 5.78 s | 8.49 s | 143 ms | 5.55 s | 8.88 s | 106 ms |
| cache+lockfile | 3.74 s | 5.20 s | 227 ms | 5.87 s | 4.80 s | 204 ms | 5.80 s |
| cache+node_modules | 113 ms | 140 ms | 267 ms | 102 ms | 156 ms | 262 ms | 109 ms |
| lockfile+node_modules | 4.09 s | 41 ms | 8.91 s | 27 ms | 52 ms | 9.10 s | 31 ms |
| cache+lockfile+node_modules | 103 ms | 44 ms | 95 ms | 29 ms | 48 ms | 110 ms | 31 ms |
| ci | 4.43 s | 5.38 s | 188 ms | 5.40 s | 4.53 s | 184 ms | 4.91 s |
| add-singleton | 222 ms | 106 ms | 734 ms | 2.94 s | 106 ms | 730 ms | 3.43 s |
| remove-singleton | 92 ms | 46 ms | 210 ms | 3.05 s | 44 ms | 204 ms | 2.69 s |
| add-overlap | 186 ms | 133 ms | 988 ms | 3.46 s | 194 ms | 983 ms | 4.32 s |
| remove-overlap | 72 ms | 46 ms | 213 ms | 2.90 s | 59 ms | 243 ms | 3.71 s |

#### node_modules scenario, bnpm 54244c3 (m10)

| Fixture | bnpm, main run (c44f8b4) | **bnpm, fixed (54244c3)** | pnpm | deno | upm | aube | bun |
|---|---|---|---|---|---|---|---|
| next | 1.28 s | **6 ms** | 26 ms | 683 ms | 45 ms | 27 ms | 1.20 s |
| astro | 732 ms | **5 ms** | 23 ms | 65 ms | 45 ms | 558 ms | 625 ms |
| vue | 1.04 s | **6 ms** | 26 ms | 87 ms | 48 ms | 710 ms | 931 ms |
| svelte | 336 ms | **4 ms** | 18 ms | 9 ms | 43 ms | 229 ms | 322 ms |
| nuxt | 973 ms | **7 ms** | 27 ms | 19 ms | 47 ms | 780 ms | 669 ms |
| large | 1.86 s | **12 ms** | 49 ms | 109 ms | 53 ms | 1.62 s | 1.48 s |

### Where bnpm still loses

- **Adding a package** (`add-singleton`, `add-overlap`): about twice Bun's time
  (`add-singleton` 177 vs 80 ms averaged over the six small fixtures; Babylon.js 222 vs 106 ms).
- **No-op installs in a workspace**: on Babylon.js, `lockfile+node_modules` takes 4.09 s against
  pnpm's 27 ms and Bun's 41 ms. bnpm's "Already up to date" shortcut is skipped whenever there
  are workspace or local links, so a monorepo always reinstalls. (Third problem; not fixed yet.)
- **Warm cache with a lockfile** (`cache+lockfile`, `ci`): Aube is 5-25x faster than everyone.
  Its default layout links node_modules to a global virtual store, so a warm install only creates
  symlinks. bnpm has the same design behind `--global-store`; its default copies files into the
  project. These scenarios measure defaults, so bnpm's opt-in store was not measured.
- **Small-project clean and lockfile installs**: averaged over the six small fixtures Bun is
  ahead on `clean` (974 vs 1,111 ms) and `lockfile` (573 vs 690 ms); bnpm wins Next.js clean.
  The all-fixture averages above include Babylon.js, where bnpm leads.

### Script start-up (`run` fixture)

`<tool> run test`, 2 warmups and 5 runs (task-runners section on the site, not part of the
package-manager average). hyperfine stopped at Vite+ (vp), whose own install step failed, so nx,
turbo and node were not timed and no JSON was written; the times are from the log
([`results/run-run-from-log.txt`](results/run-run-from-log.txt)).

| Tool | Mean |
| --- | --- |
| bnpm | 2.3 ms |
| bun | 3.1 ms |
| aube | 5.5 ms |
| yarn (zpm) | 8.3 ms |
| pnpm | 12.4 ms |
| deno | 20.4 ms |
| upm | 41.0 ms |
| npm | 86.8 ms |
| vlt | 97.9 ms |
| yarn | 145.3 ms |
| yarn (berry) | 217.7 ms |

## How this run differs from benchmarks.vlt.io

| | benchmarks.vlt.io (2026-12-28) | This run |
| --- | --- | --- |
| Machine | GitHub `ubuntu-24.04-arm`, 4 cores, 16 GB, arm64 | EC2 m7i-flex.large, 2 vCPU, 8 GB, x86-64 |
| vlt's registry | vlt's own (`registry.vlt.io`, needs vlt's token) | registry.npmjs.org, like every tool |
| Yarn 6 | pinned 6.0.0-rc.20 | then-current canary 6.0.0-rc.25 |
| Scenarios | 13 + `ci+setup` (not in the average) | the 13 in the average; `ci+setup` skipped (it installs the tool, which for bnpm would have been the v0.3.1 release, not the build under test) |
| Machines | one runner per fixture and scenario | one machine per fixture; Babylon.js split over m2, m3 and helpers m11-m13 (same image, commits and versions; each scenario from one machine) |

Absolute times differ from the site (half the cores); rankings are comparable because every
tool ran on identical machines. For reference, vlt's own 2026-12-28 average on its hardware:
Bun 0.331 s, Aube 0.370, Deno 0.614, pnpm 0.636, vlt 0.799, upm 0.900, zpm 1.173, berry 4.316,
npm 5.225, Yarn 9.377. The order of the tools both runs share is the same except for two swapped
pairs: Aube and Deno, and vlt and upm.

Other notes:

- In the `cache` scenario bnpm can reuse a resolution it cached for the same package.json within
  five minutes. That is its default behaviour, so it was left on.
- Disclosure: set up by bnpm's author. The suite is vlt's at
  [23314b3](https://github.com/vltpkg/benchmarks/tree/23314b3c28e5b9509a59b5b3542dfb77279dd60f),
  changed only by [`add-bnpm.pl`](add-bnpm.pl) (bnpm added where upm is, plus vlt pointed at
  npmjs); every result file is here.

## Files

- [`main/`](main/), [`with-fixes/`](with-fixes/): one page per scenario plus `average.md`, in the site's format; `summary.json` per set.
- [`results/main/`](results/main/), [`results/after/`](results/after/): hyperfine `benchmarks.json`, `package-count.json` and `process-count.json` per fixture and scenario (main run; m9/m10 runs).
- [`add-bnpm.pl`](add-bnpm.pl): adds bnpm to a vltpkg/benchmarks checkout.
- [`aws/`](aws/): machine setup, the per-machine runner and an example user-data script.
- [`tools/`](tools/): merge (`vltmerge.sh`), aggregate (`vltagg.mjs`) and page generator (`vltreport.mjs`); the generator reproduces benchmarks.vlt.io's 2026-12-28 average leaderboard exactly from vlt's published files.

### Reproduce

```sh
git clone https://github.com/vltpkg/benchmarks && cd benchmarks
git checkout 23314b3c28e5b9509a59b5b3542dfb77279dd60f
perl /path/to/bnpm/bench/vlt/add-bnpm.pl suite      # needs bnpm on PATH
cd suite && bash scripts/setup.sh && cd ..
BENCH_WARMUP=2 BENCH_RUNS=5 ./suite/bench run --fixtures=next --variation=clean
node /path/to/bnpm/bench/vlt/tools/vltreport.mjs suite/results out /path/to/bnpm/bench/vlt/tools/meta-main.json
```
