# Run 5: bnpm 0.4.4 on vlt's benchmark suite

The fifth run of vlt's suite ([vltpkg/benchmarks](https://github.com/vltpkg/benchmarks) at
[23314b3](https://github.com/vltpkg/benchmarks/tree/23314b3c28e5b9509a59b5b3542dfb77279dd60f)),
done the same way as [run 2](../run2/README.md):
- the same 7 fixtures, the 13 scenarios of the site's average, and the `run` test;
- vlt's hyperfine settings, cleanup between runs and package counting;
- the same tool versions, with Yarn 6 pinned to 6.0.0-rc.20;
- the site's arithmetic.

Runs 3 and 4 were partial runs on 0.4.1 and 0.4.2. They found the problems fixed in 0.4.3 and
0.4.4, and are not published.

Run: 2027-01-02, AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64, Ubuntu 24.04), the same machine
type as run 2. Six fixtures and the `run` test ran **bnpm 0.4.3** on eight machines.

That run showed a Babylon.js slowdown that had been in bnpm since 0.4.0 (below). It was fixed
in **0.4.4**, and all 13 Babylon.js scenarios were then run again with every tool, on seven
machines. Those results replace 0.4.3's.

0.4.4 changes only how workspace members are linked, and Babylon.js is the only workspace
fixture, so the other six fixtures give the same numbers on either version. No tool failed a
run. Pages in the site's format are in [`pages/`](pages/), and every result file is in
[`results/`](results/).

## Average: [`pages/average.md`](pages/average.md)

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

**bnpm (global store)** and **bnpm** keep the best and second-best averages; Bun is third.
bnpm (global store) is fastest in 43 of the 91 fixture/scenario cells, Bun in 33 and bnpm in 15
(run 2: 41, 37 and 13).

## Run 2 (0.3.3) to run 5 (0.4.4)

Mean over all seven fixtures, and over the six without Babylon.js:

| Tool | Run 2 | Run 5 | Change | Run 2, six fixtures | Run 5, six fixtures | Change |
|---|---|---|---|---|---|---|
| bnpm (global store) | 315 ms | 345 ms | +10% | 159 ms | 143 ms | −10% |
| bnpm | 494 ms | 596 ms | +21% | 202 ms | 174 ms | −14% |
| bun | 649 ms | 679 ms | +5% | 221 ms | 236 ms | +7% |
| deno | 810 ms | 821 ms | +1% | 447 ms | 443 ms | −1% |
| aube | 910 ms | 932 ms | +2% | 423 ms | 463 ms | +10% |
| pnpm | 1.10 s | 1.13 s | +3% | 501 ms | 517 ms | +3% |
| upm | 1.25 s | 1.28 s | +2% | 733 ms | 753 ms | +3% |
| vlt | 1.29 s | 1.37 s | +6% | 834 ms | 900 ms | +8% |
| yarn (zpm) | 2.48 s | 2.65 s | +7% | 1.02 s | 1.06 s | +4% |
| npm | 4.97 s | 5.45 s | +10% | 3.04 s | 3.46 s | +14% |
| yarn (berry) | 5.76 s | 6.04 s | +5% | 3.31 s | 3.43 s | +4% |
| yarn | 11.14 s | 11.56 s | +4% | 6.15 s | 6.35 s | +3% |

- Every other tool was 1-14% slower than in run 2, with the same versions and the same machine
  type: the network, the registry or the machines were slower that day. Compare bnpm with its
  neighbours in the same run, not only with its own run-2 time.
- On the six fixtures without Babylon.js, bnpm is 14% faster than 0.3.3 and 26% ahead of Bun
  (9% in run 2).
- The seven-fixture averages went up because of Babylon.js, where 0.4.x installs more packages
  than 0.3.3, for correctness (below).

### By fixture

Mean over the 13 scenarios:

| Fixture | bnpm run 2 | bnpm run 5 | global store run 2 | global store run 5 | Bun run 2 | Bun run 5 |
|---|---|---|---|---|---|---|
| next | 232 ms | 207 ms | 196 ms | 179 ms | 317 ms | 310 ms |
| astro | 140 ms | 118 ms | 127 ms | 100 ms | 164 ms | 180 ms |
| vue | 160 ms | 159 ms | 142 ms | 135 ms | 205 ms | 236 ms |
| svelte | 87 ms | 49 ms | 80 ms | 48 ms | 78 ms | 74 ms |
| nuxt | 248 ms | 156 ms | 150 ms | 136 ms | 186 ms | 189 ms |
| large | 348 ms | 356 ms | 257 ms | 258 ms | 375 ms | 425 ms |
| babylon | 2.24 s | 3.13 s | 1.25 s | 1.56 s | 3.22 s | 3.34 s |

### By scenario, six fixtures (Babylon.js excluded)

| Scenario | bnpm run 2 | bnpm run 5 | global store run 2 | global store run 5 | Bun run 2 | Bun run 5 |
|---|---|---|---|---|---|---|
| clean | 1.09 s | 1.06 s | 1.01 s | 999 ms | 946 ms | 1.02 s |
| cache | 106 ms | 120 ms | 19 ms | 21 ms | 112 ms | 123 ms |
| lockfile | 871 ms | 683 ms | 630 ms | 613 ms | 566 ms | 624 ms |
| node_modules | 2 ms | 3 ms | 2 ms | 3 ms | 864 ms | 909 ms |
| cache+lockfile | 106 ms | 118 ms | 19 ms | 20 ms | 93 ms | 100 ms |
| cache+node_modules | 2 ms | 3 ms | 2 ms | 3 ms | 31 ms | 32 ms |
| lockfile+node_modules | 2 ms | 2 ms | 2 ms | 2 ms | 9 ms | 9 ms |
| cache+lockfile+node_modules | 2 ms | 2 ms | 2 ms | 2 ms | 9 ms | 9 ms |
| ci | 105 ms | 114 ms | 19 ms | 20 ms | 93 ms | 96 ms |
| add-singleton | 177 ms | 67 ms | 177 ms | 69 ms | 55 ms | 58 ms |
| remove-singleton | 15 ms | 16 ms | 16 ms | 18 ms | 11 ms | 11 ms |
| add-overlap | 136 ms | 67 ms | 145 ms | 69 ms | 71 ms | 58 ms |
| remove-overlap | 15 ms | 16 ms | 16 ms | 17 ms | 11 ms | 11 ms |

- **Adding a package** is 2.6× faster (177 → 67 ms) and now close to Bun (58 ms). bnpm asks
  for the new package's latest version first instead of its whole history, and links only
  what changed.
- **lockfile** (a lockfile, nothing downloaded): 871 → 683 ms. Run 2 had one Nuxt run stalled
  for 5 s on a download; 0.4.0 retries a stalled request on a second connection (#8).
- **Warm installs in the default layout** (`cache`, `cache+lockfile`, `ci`) are 8-14 ms slower.
  Bun moved by 3-11 ms in the same scenarios, so most of it is the slower day. Part may be the
  peer-variant pass added in 0.4.0. With `--global-store` the change is 1-2 ms.

## Babylon.js

| Scenario | bnpm 0.3.3 (run 2) | bnpm 0.4.3 | bnpm 0.4.4 | global store 0.3.3 | 0.4.3 | 0.4.4 | Bun (run 5) | pnpm (run 5) |
|---|---|---|---|---|---|---|---|---|
| clean | 9.04 s | 13.32 s | 12.29 s | 9.22 s | 13.75 s | 11.53 s | 11.19 s | 17.64 s |
| cache | 4.37 s | 7.44 s | 6.31 s | 192 ms | 1.86 s | 153 ms | 5.33 s | 6.06 s |
| lockfile | 6.66 s | 10.16 s | 8.16 s | 5.93 s | 9.81 s | 7.56 s | 8.97 s | 15.65 s |
| node_modules | 12 ms | 14 ms | 14 ms | 12 ms | 13 ms | 14 ms | 5.76 s | 105 ms |
| cache+lockfile | 3.85 s | 8.06 s | 6.43 s | 130 ms | 1.95 s | 94 ms | 5.65 s | 6.03 s |
| cache+node_modules | 13 ms | 14 ms | 14 ms | 13 ms | 14 ms | 15 ms | 145 ms | 110 ms |
| lockfile+node_modules | 19 ms | 20 ms | 21 ms | 19 ms | 20 ms | 21 ms | 45 ms | 29 ms |
| cache+lockfile+node_modules | 21 ms | 21 ms | 20 ms | 21 ms | 21 ms | 20 ms | 44 ms | 28 ms |
| ci | 4.67 s | 7.88 s | 6.97 s | 130 ms | 1.97 s | 102 ms | 5.94 s | 5.45 s |
| add-singleton | 214 ms | 1.86 s | 135 ms | 224 ms | 1.98 s | 229 ms | 90 ms | 2.89 s |
| remove-singleton | 59 ms | 1.76 s | 83 ms | 107 ms | 1.81 s | 162 ms | 46 ms | 2.67 s |
| add-overlap | 145 ms | 1.84 s | 145 ms | 132 ms | 1.95 s | 248 ms | 104 ms | 3.43 s |
| remove-overlap | 59 ms | 1.79 s | 78 ms | 108 ms | 1.81 s | 159 ms | 55 ms | 2.60 s |

- **0.4.0 to 0.4.3 had a regression in workspaces.** Linking each `workspace:`, `file:` or
  `link:` dependency searched the whole workspace again for its members, and `packages/**/*`
  walks every folder. On Babylon.js that added about 1.8 s to every install that links
  anything: adding one package took 1.9 s instead of 0.2 s. 0.4.4 finds the members once per
  install ([#114](https://github.com/kumarrishav/bnpm/pull/114)); the links are identical.
- **0.4.x installs 85 more packages on Babylon.js (1,723 against 1,638).** Some of its members
  use React 18 and others React 19. bnpm 0.3.3 gave every member the same copy of the packages
  that depend on React, so some members got the wrong React. Since 0.4.0 each group gets its
  own copy, as pnpm does. That adds about 62,000 files, 50,000 of them a second
  `@fluentui/react-icons`.
- In the default layout every file is a hard link in the project, so those extra files cost
  1.5-2.5 s in `clean`, `cache`, `lockfile`, `cache+lockfile` and `ci`. With `--global-store`
  the project holds only symlinks, and 0.4.4's warm installs are faster than 0.3.3's (94-153 ms
  against 130-192 ms).
- With `--global-store`, adding or removing a package on Babylon.js takes 50-115 ms longer
  than in 0.3.3 (159-248 ms). The cause is not investigated yet; the default layout is at or
  below 0.3.3 there (78-145 ms).

## Where bnpm still loses

- **Adding or removing a package**: Bun is 5-10 ms quicker on the six small fixtures and
  25-45 ms quicker on Babylon.js (up to 145 ms against bnpm's global store).
- **First installs** (`clean`): Bun wins on Astro, Nuxt, Svelte, Large and Babylon.js.
- **Warm installs with a lockfile in the default layout** (`cache+lockfile`, `ci`): 114-118 ms
  against Bun's 96-100 ms on six fixtures, and 6.4-7.0 s against 5.7-5.9 s on Babylon.js.
  bnpm hard-links every file into the project. With `--global-store` these take about 20 ms.

## Script start-up (`run` fixture)

`<tool> run test`, 2 warmups and 5 runs (`results/run/run/benchmarks.json`):

| Tool | Run 5 | Run 2 |
| --- | --- | --- |
| bnpm | 2.3 ms | 2.6 ms |
| bnpm (global store) | 2.3 ms | 2.7 ms |
| bun | 3.0 ms | 3.4 ms |
| aube | 5.3 ms | 6.2 ms |
| node | 5.8 ms | 6.2 ms |
| yarn (zpm) | 10.0 ms | 12.1 ms |
| pnpm | 12.3 ms | 14.2 ms |
| deno | 16.9 ms | 19.0 ms |
| upm | 38.9 ms | 46.1 ms |
| npm | 85.4 ms | 92.0 ms |
| vlt | 94.0 ms | 106.5 ms |
| yarn | 140.6 ms | 160.0 ms |
| turbo | 148.8 ms | 163.1 ms |
| yarn (berry) | 208.8 ms | 223.2 ms |
| nx | 683.4 ms | 755.4 ms |

## How it differs from benchmarks.vlt.io

| | benchmarks.vlt.io | This run |
| --- | --- | --- |
| Machine | GitHub `ubuntu-24.04-arm`, 4 cores, arm64 | EC2 m7i-flex.large, 2 vCPU, x86-64 |
| vlt's registry | vlt's own (needs vlt's token) | registry.npmjs.org, like every tool |
| Scenarios | 13 plus `ci+setup` (not in the average) | the 13 in the average |
| bnpm | not on the site | bnpm (default) and bnpm (global store), each its own row |

Absolute times differ from the site; rankings compare, because every tool ran on identical
machines. In the `cache` scenario bnpm can reuse a resolution it cached for the same
package.json within five minutes. That is its default, so it was left on. Run set up by bnpm's
author.

## Files

- [`pages/`](pages/): `average.md` plus one page per scenario, in the site's format.
- [`results/`](results/): `benchmarks.json`, `package-count.json` and `process-count.json` per
  fixture and scenario, plus `run/run`.
- [`add-bnpm.pl`](add-bnpm.pl): adds `bnpm` and `bnpmgvs` to a vltpkg/benchmarks checkout (the
  same as run 2's).
- [`aws/`](aws/): machine setup and runner, and an example user-data script. Each machine
  shuts itself down when its share is done.
- [`tools/`](tools/): the aggregate and page-generator scripts and this run's metadata.

Reproduce the pages: `node tools/vltagg.mjs results agg.json` and
`node tools/vltreport.mjs results pages tools/meta-run5.json`.
