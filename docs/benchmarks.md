# Benchmarks

bnpm 0.3.1 compared with Bun 1.5.0 (default and global-store modes), pnpm 12.31.0 (default
and global virtual store), Aube 2.14.0 and npm 11.8.0, on ten freshly scaffolded projects.

**Result.** bnpm's default layout was fastest in 22 of 50 cells against the other tools'
default modes, and within 100 ms in 15 more. Comparing each tool's fastest mode (bnpm with
`--global-store` against Bun's and pnpm's global stores), bnpm was fastest in 36 of 50.

- **Repeat installs:** fastest on all ten projects, in 3–8 ms.
- **Cold installs:** bnpm wins clearly on Next.js (1.9 s against Bun's 2.8 s) and Vue. Bun wins
  on the largest projects, Docusaurus and NestJS.
- **Warm installs:** bnpm's default layout is close to Bun's default. bnpm's global store is the
  fastest mode of any tool.

Times are in milliseconds and are medians. In each summary cell the fastest tool is in
**bold**, and bnpm's default layout is compared with the fastest other tool in any mode.

| Project | Packages | Cold | Cold + lockfile | Warm | Warm + lockfile | No-op |
|---|---|---|---|---|---|---|
| Vite React | 173 | **806** vs 882 (Bun) | 317 vs **289** (Bun) | 45 vs **39** (Bun global store) | 45 vs **12** (Bun global store) | **4** vs 6 (Bun) |
| Next.js 15 | 331 | **1,920** vs 2,771 (Bun) | **1,630** vs 2,948 (Bun) | 131 vs **117** (Bun global store) | 131 vs **74** (Bun global store) | **5** vs 6 (Aube) |
| NestJS | 636 | 1,998 vs **1,498** (Bun) | 1,338 vs **1,088** (Bun) | 220 vs **71** (Bun global store) | 210 vs **37** (Bun global store) | **5** vs 12 (Bun) |
| Astro | 188 | 895 vs **760** (Bun) | 700 vs **571** (Bun) | 76 vs **29** (Bun global store) | 75 vs **20** (Bun global store) | **4** vs 6 (Bun global store) |
| SvelteKit | 52 | 1,054 vs **972** (Bun global store) | 879 vs **828** (Bun) | **623** vs 626 (Bun) | 626 vs **611** (Bun) | **3** vs 8 (Aube) |
| Angular | 503 | 1,861 vs **1,729** (Bun) | 1,295 vs **1,094** (Bun) | 246 vs **155** (Bun global store) | 235 vs **117** (Aube) | **6** vs 11 (Bun) |
| Vue | 336 | **1,079** vs 1,174 (Bun) | 819 vs **680** (Bun) | 79 vs **46** (Bun global store) | 79 vs **18** (Bun global store) | **5** vs 8 (Bun) |
| React Router | 185 | 833 vs **785** (Bun) | 447 vs **365** (Bun) | 50 vs **34** (Bun global store) | 49 vs **14** (Bun global store) | **4** vs 7 (Bun) |
| Docusaurus | 1176 | 4,342 vs **2,966** (Bun) | 2,937 vs **1,849** (Bun) | 279 vs **144** (Bun global store) | 287 vs **78** (Bun global store) | **8** vs 17 (pnpm global store) |
| Expo | 444 | 2,173 vs **2,126** (Bun) | 1,807 vs **1,698** (Bun) | 308 vs **124** (Bun global store) | 211 vs **100** (Bun global store) | **5** vs 6 (Aube) |

> **Two bnpm layouts.** "bnpm" is the default: an isolated `node_modules` (pnpm's design)
> whose files are hard-linked into the project, so every bundler can read them. "bnpm global
> store" is the opt-in `--global-store` mode: symlinks into a store shared by all projects.
> It gives the fastest warm installs, but it doesn't work with bundlers that refuse files
> outside the project, such as Turbopack in Next.js 16. Bun's global-store mode has the same
> limitation. bnpm 0.3.0 used the global store by default, which is why its report showed
> faster warm times.

## On vlt's benchmark suite

These are vlt's own benchmarks ([vltpkg/benchmarks](https://github.com/vltpkg/benchmarks), the data behind
[benchmarks.vlt.io](https://benchmarks.vlt.io)), with bnpm added:
- 11 other package managers, including Deno, vlt, upm and three Yarns;
- seven fixtures, including the Babylon.js monorepo;
- 13 scenarios, run with vlt's settings on 2-vCPU x86 EC2 machines.

Full pages, raw data and method are in [bench/vlt/](../bench/vlt/README.md).

- **Run 2, bnpm 0.3.3** ([bench/vlt/run2](../bench/vlt/run2/README.md)):
  - bnpm with `--global-store` has the best average (0.315 s), bnpm's default layout the second
    (0.494 s), then Bun (0.649 s), Deno, Aube and pnpm. No tool failed a run.
  - Without the global-store row, bnpm is fastest in 6 of 13 scenarios (`clean`, `lockfile`, and
    every scenario with `node_modules` present), Bun in 4 (add and remove) and Aube in 3 (warm
    installs with a lockfile, where its default global store only creates symlinks).
- **Run 1, bnpm 0.3.1:**
  - It found two workspace bugs, which made Babylon.js fail, and a missing hidden lockfile, which
    made the `node_modules` scenario slow. Both are fixed in 0.3.2.
  - On the six fixtures it completed, bnpm was second to Bun.
- **Still behind:** adding a package is about three times slower than Bun, mostly the network
  fetch of the new package.

## Why bnpm is fast

**Compared with pnpm and npm,** most of the difference is the runtime and the pipeline.

1. **No JavaScript runtime.** bnpm is a native binary written in Blood, with a small C engine
   for the hot paths: networking, decompression, hashing and file operations. pnpm and npm
   spend 100–300 ms starting Node before doing any work, then pay interpreter overhead on
   every package.
2. **One HTTP/2 connection.** All metadata and tarball requests are multiplexed over a single
   libcurl connection, so packages don't each pay for connection setup.
3. **Less metadata.**
   - bnpm requests the abbreviated package documents, not the full ones, which can be
     megabytes.
   - It caches them for 5 minutes and revalidates with ETags.
   - The cache is per registry.
4. **Overlapped stages.** Worker threads unpack each tarball as soon as it arrives:
   libdeflate decompression, a SHA-512 integrity check, then extraction into the store. In the
   default layout, the same worker then links the package into `node_modules` while other
   downloads are still in flight. pnpm runs these as more separate phases.

**Compared with Bun,** which is also native, bnpm's edge comes from skipping work entirely.

1. **Repeat installs.** bnpm records what it last installed. When neither `package.json` nor
   the lockfile has changed, it exits after reading one file and starts no threads: 3–8 ms.
   Bun still checks the tree. On SvelteKit it also reruns the project's `prepare` script, so
   its repeat install takes about 600 ms.
2. **Cached resolution.** When the dependency specs and registry configuration are unchanged,
   bnpm reuses the previous resolution and skips the dependency solve.
3. **Linking without directory scans.** While unpacking a package, bnpm writes a list of its
   folders and files beside it in the store. Linking then makes one `mkdirat` per folder and
   one `linkat` per file through two directory handles, with no `readdir` or `stat` calls.
   This made Next.js warm installs about 20% faster.
4. **macOS clones.** On APFS, one `clonefile` call copies a whole package copy-on-write.
5. **Global store, when chosen.** Each package version and its dependency set is stored once
   for all projects, so a warm install is a few thousand symlinks: 12–49 ms here.

## Where bnpm is slower

- **Cold installs of very large projects in the default layout.** On Docusaurus (about 1,200
  packages and 30,000 files), bnpm and Bun use almost the same CPU on a cold install: 3.5 s
  against 3.4 s. Yet bnpm takes 4.3 s against Bun's 3.0 s. The gap is filesystem time: bnpm
  creates a hard link for every file in the project. With `--global-store`, which links each
  package folder instead, bnpm takes 3.1 s. NestJS and Angular show the same effect on a
  smaller scale. Linking whole folders at a time, or unpacking straight into the project, is
  the next thing to try.
- **Warm installs with a lockfile in the default layout.** The same per-file linking costs
  50–200 ms on large projects. The global-store modes of bnpm and Bun avoid it.
- **Memory.** bnpm's peak memory on cold installs is 2–3× Bun's, because it inflates whole
  tarballs in memory, which is faster than streaming. `BNPM_LOW_MEMORY=1` gives up about 5%
  speed for about 20% less peak memory. Warm installs use 8–10 MB.
- **Cold installs in general** run CPU-bound on 2 vCPUs for every tool: plain curl fetches the
  Next.js app's 103 MB of tarballs in about 0.3 s. bnpm's other small cold gaps come from
  metadata latency and the system OpenSSL 3.0 (Bun embeds BoringSSL).

## Method

- **Hosts.** Three identical AWS EC2 m7i-flex.large instances in us-east-2 (2 vCPU Intel Xeon
  Platinum 8488C, 8 GB RAM, gp3 EBS, Ubuntu 24.04), each set up by the same script and
  running nothing else. Each machine ran one main app plus two or three new projects.
  Node 24.13.1, bnpm 0.3.1 at commit `4827626`.
- **Projects.** Each was generated on the instance by its official scaffolder in generate-only
  mode:
  - create-vite (react-ts)
  - create-next-app 15
  - Nest CLI 11
  - create-astro (minimal)
  - `sv create` (SvelteKit minimal)
  - Angular CLI 20
  - create-vue
  - create-react-router
  - create-docusaurus (classic)
  - create-expo-app (blank-typescript)

  Every one of them builds after a bnpm install with the default layout (Expo has no build
  script). So does a Turborepo monorepo with two Next.js 16 apps.
- **Scenarios.**
  - *Cold*: no cache, no lockfile.
  - *Cold + lockfile*: no cache, the tool's own lockfile.
  - *Warm*: cache filled by an install just before, no lockfile.
  - *Warm + lockfile*: the same, plus the lockfile.
  - *No-op*: everything already installed.

  Every tool gets its own empty `HOME` for each measurement, so "cold" really is cold.
- **Rounds.** Rounds are round-robin: round 1 runs every tool (in rotating order) before
  round 2 starts, so network drift affects every tool equally. The three main apps ran 5
  rounds per cell, the seven new projects 3. Wall time is measured from process start to
  exit; CPU and peak memory come from GNU `time -v`.
- **Variance.** Cold installs vary a lot from round to round because of registry and CDN
  latency. Treat cold differences under about 10% as a tie.
- **Correctness.** On large projects (react-scripts, Gatsby, and a union of about 2,200
  packages) a checker that resolves every dependency edge the way Node does found no problems
  in bnpm's trees. Lockfiles are byte-identical across fresh installs.

## Results by project

### Vite React

A fresh Vite + React + TypeScript app from create-vite (react-ts template).

| Tool | Cold | Cold + lockfile | Warm | Warm + lockfile | No-op |
|---|---|---|---|---|---|
| bnpm | 806 | 317 | 45 | 45 | 4 |
| bnpm global store | **773** | 335 | **12** | 12 | **4** |
| Bun | 882 | **289** | 66 | 39 | 6 |
| Bun global store | 891 | 364 | 39 | **12** | 6 |
| pnpm | 2,434 | 1,487 | 276 | 140 | 14 |
| pnpm global store | 3,063 | 1,452 | 195 | 66 | 14 |
| Aube | 2,622 | 749 | 378 | 65 | 15 |
| npm | 16.1 s | 2,459 | 4,395 | 1,465 | 350 |

CPU seconds (user + system) and peak memory, cold / cold + lockfile: bnpm 1.05 s, 269 MB / 0.51 s, 104 MB; Bun 1.28 s, 135 MB / 0.47 s, 45 MB. Installed packages: bnpm 173, Bun 173, npm 174.

### Next.js 15

A fresh Next.js 15 app from create-next-app: TypeScript, ESLint, Tailwind CSS, App Router.

| Tool | Cold | Cold + lockfile | Warm | Warm + lockfile | No-op |
|---|---|---|---|---|---|
| bnpm | **1,920** | **1,630** | 131 | 131 | 5 |
| bnpm global store | 2,518 | 2,219 | **19** | **19** | **5** |
| Bun | 2,771 | 2,948 | 165 | 123 | 10 |
| Bun global store | 3,254 | 3,589 | 117 | 74 | 10 |
| pnpm | 6,064 | 4,657 | 607 | 377 | 16 |
| pnpm global store | 6,216 | 4,795 | 359 | 106 | 15 |
| Aube | 5,869 | 3,190 | 527 | 234 | 6 |
| npm | 27.0 s | 9,435 | 10.0 s | 6,411 | 512 |

CPU seconds (user + system) and peak memory, cold / cold + lockfile: bnpm 2.90 s, 592 MB / 2.07 s, 507 MB; Bun 3.17 s, 212 MB / 1.58 s, 142 MB. Installed packages: bnpm 331, Bun 328, npm 334.

### NestJS

A fresh NestJS 11 API from the Nest CLI: Express, Jest, ESLint, Prettier, TypeScript.

| Tool | Cold | Cold + lockfile | Warm | Warm + lockfile | No-op |
|---|---|---|---|---|---|
| bnpm | 1,998 | 1,338 | 220 | 210 | 5 |
| bnpm global store | 1,979 | 1,364 | **29** | **28** | **5** |
| Bun | **1,498** | **1,088** | 216 | 176 | 12 |
| Bun global store | 1,982 | 1,387 | 71 | 37 | 13 |
| pnpm | 4,394 | 2,826 | 698 | 406 | 13 |
| pnpm global store | 3,677 | 2,995 | 446 | 135 | 14 |
| Aube | 3,446 | 2,038 | 389 | 84 | 36 |
| npm | 27.2 s | 7,487 | 10.4 s | 4,854 | 633 |

CPU seconds (user + system) and peak memory, cold / cold + lockfile: bnpm 2.07 s, 302 MB / 1.34 s, 106 MB; Bun 2.15 s, 159 MB / 1.20 s, 55 MB. Installed packages: bnpm 636, Bun 630, npm 634.

### Astro

A fresh Astro site from create-astro (minimal template). New project: 3 rounds.

| Tool | Cold | Cold + lockfile | Warm | Warm + lockfile | No-op |
|---|---|---|---|---|---|
| bnpm | 895 | 700 | 76 | 75 | 4 |
| bnpm global store | 857 | 692 | **12** | **13** | **4** |
| Bun | **760** | **571** | 72 | 63 | 6 |
| Bun global store | 855 | 703 | 29 | 20 | 6 |
| pnpm | 1,993 | 1,636 | 348 | 235 | 16 |
| pnpm global store | 1,913 | 1,900 | 205 | 72 | 16 |
| Aube | 2,020 | 1,003 | 303 | 33 | 13 |
| npm | 14.8 s | 4,866 | 5,069 | 2,882 | 364 |

CPU seconds (user + system) and peak memory, cold / cold + lockfile: bnpm 1.39 s, 247 MB / 1.07 s, 187 MB; Bun 1.13 s, 97 MB / 0.95 s, 78 MB. Installed packages: bnpm 188, Bun 188, npm 203.

### SvelteKit

A fresh SvelteKit app from sv create (minimal, TypeScript). Its own prepare script (svelte-kit sync) runs on every install, for every tool. New project: 3 rounds.

| Tool | Cold | Cold + lockfile | Warm | Warm + lockfile | No-op |
|---|---|---|---|---|---|
| bnpm | 1,054 | 879 | 623 | 626 | 3 |
| bnpm global store | 1,046 | 896 | **610** | **607** | **3** |
| Bun | 988 | **828** | 626 | 611 | 599 |
| Bun global store | **972** | 847 | 640 | 628 | 615 |
| pnpm | 1,414 | 1,466 | 734 | 673 | 14 |
| pnpm global store | 1,413 | 1,477 | 723 | 648 | 13 |
| Aube | 1,811 | 951 | 922 | 624 | 8 |
| npm | 7,613 | 2,471 | 3,244 | 1,778 | 903 |

CPU seconds (user + system) and peak memory, cold / cold + lockfile: bnpm 1.43 s, 193 MB / 1.29 s, 163 MB; Bun 1.39 s, 164 MB / 1.22 s, 159 MB. Installed packages: bnpm 52, Bun 52, npm 54.

### Angular

A fresh Angular 20 app from ng new (defaults). New project: 3 rounds.

| Tool | Cold | Cold + lockfile | Warm | Warm + lockfile | No-op |
|---|---|---|---|---|---|
| bnpm | 1,861 | 1,295 | 246 | 235 | 6 |
| bnpm global store | **1,572** | **1,061** | **26** | **25** | **6** |
| Bun | 1,729 | 1,094 | 253 | 234 | 11 |
| Bun global store | 1,826 | 1,534 | 155 | 136 | 11 |
| pnpm | 3,743 | 2,958 | 799 | 433 | 14 |
| pnpm global store | 3,279 | 2,982 | 427 | 132 | 14 |
| Aube | 3,946 | 2,302 | 550 | 117 | 33 |
| npm | 26.0 s | 6,646 | 9,438 | 4,441 | 576 |

CPU seconds (user + system) and peak memory, cold / cold + lockfile: bnpm 2.51 s, 341 MB / 1.66 s, 142 MB; Bun 2.07 s, 112 MB / 1.49 s, 73 MB. Installed packages: bnpm 503, Bun 487, npm 491.

### Vue

A fresh Vue 3 app from create-vue: TypeScript, Router, Pinia, Vitest, ESLint. New project: 3 rounds.

| Tool | Cold | Cold + lockfile | Warm | Warm + lockfile | No-op |
|---|---|---|---|---|---|
| bnpm | **1,079** | 819 | 79 | 79 | 5 |
| bnpm global store | 1,196 | **646** | **20** | 20 | **4** |
| Bun | 1,174 | 680 | 98 | 69 | 8 |
| Bun global store | 1,387 | 886 | 46 | **18** | 9 |
| pnpm | 4,014 | 2,561 | 449 | 266 | 16 |
| pnpm global store | 4,415 | 2,416 | 287 | 95 | 17 |
| Aube | 2,797 | 1,253 | 522 | 57 | 21 |
| npm | 24.2 s | 5,023 | 10.3 s | 2,891 | 458 |

CPU seconds (user + system) and peak memory, cold / cold + lockfile: bnpm 1.77 s, 344 MB / 1.08 s, 172 MB; Bun 1.83 s, 158 MB / 0.94 s, 70 MB. Installed packages: bnpm 336, Bun 335, npm 339.

### React Router

A fresh React Router 7 framework app from create-react-router. New project: 3 rounds.

| Tool | Cold | Cold + lockfile | Warm | Warm + lockfile | No-op |
|---|---|---|---|---|---|
| bnpm | 833 | 447 | 50 | 49 | 4 |
| bnpm global store | 804 | 401 | **13** | **13** | **4** |
| Bun | **785** | **365** | 63 | 42 | 7 |
| Bun global store | 816 | 465 | 34 | 14 | 7 |
| pnpm | 1,837 | 1,546 | 478 | 136 | 15 |
| pnpm global store | 1,558 | 1,429 | 180 | 67 | 15 |
| Aube | 2,036 | 713 | 428 | 34 | 15 |
| npm | 13.8 s | 3,041 | 4,913 | 1,822 | 369 |

CPU seconds (user + system) and peak memory, cold / cold + lockfile: bnpm 1.25 s, 288 MB / 0.72 s, 155 MB; Bun 1.27 s, 109 MB / 0.61 s, 57 MB. Installed packages: bnpm 185, Bun 181, npm 184.

### Docusaurus

A fresh Docusaurus site (classic template, TypeScript): about 1,200 packages. New project: 3 rounds.

| Tool | Cold | Cold + lockfile | Warm | Warm + lockfile | No-op |
|---|---|---|---|---|---|
| bnpm | 4,342 | 2,937 | 279 | 287 | **8** |
| bnpm global store | 3,078 | 2,437 | **48** | **49** | 9 |
| Bun | **2,966** | **1,849** | 304 | 245 | 19 |
| Bun global store | 3,536 | 2,775 | 144 | 78 | 23 |
| pnpm | 5,494 | 4,040 | 1,381 | 1,433 | 17 |
| pnpm global store | 6,029 | 4,488 | 739 | 313 | 17 |
| Aube | 6,783 | 3,212 | 654 | 158 | 70 |
| npm | 50.4 s | 11.0 s | 13.9 s | 6,535 | 1,142 |

CPU seconds (user + system) and peak memory, cold / cold + lockfile: bnpm 3.52 s, 447 MB / 2.21 s, 230 MB; Bun 3.41 s, 178 MB / 1.88 s, 104 MB. Installed packages: bnpm 1176, Bun 1163, npm 1175.

### Expo

A fresh Expo (React Native) app, blank TypeScript template. New project: 3 rounds.

| Tool | Cold | Cold + lockfile | Warm | Warm + lockfile | No-op |
|---|---|---|---|---|---|
| bnpm | 2,173 | 1,807 | 308 | 211 | 5 |
| bnpm global store | **2,043** | 1,718 | **21** | **21** | **5** |
| Bun | 2,126 | **1,698** | 212 | 229 | 10 |
| Bun global store | 2,769 | 1,928 | 124 | 100 | 11 |
| pnpm | 4,587 | 4,290 | 605 | 394 | 13 |
| pnpm global store | 4,805 | 4,036 | 353 | 110 | 14 |
| Aube | 4,085 | 2,438 | 511 | 354 | 6 |
| npm | 25.7 s | 8,784 | 9,213 | 5,270 | 525 |

CPU seconds (user + system) and peak memory, cold / cold + lockfile: bnpm 2.77 s, 399 MB / 2.16 s, 307 MB; Bun 2.47 s, 194 MB / 1.94 s, 172 MB. Installed packages: bnpm 444, Bun 443, npm 445.

## Reproduce

The harness is in [`bench/`](https://github.com/kumarrishav/bnpm/tree/main/bench): `bench.mjs` runs the round-robin benchmark for one
project folder, `report.mjs` renders the HTML report, and `tables.mjs` prints the tables on
this page. The raw results are in
`bench/results/`.

```sh
cd bench
TOOLS_DIR=/path/to/tools RUNS=5 node bench.mjs <project-folder>   # writes results-<project>.json
```

`TOOLS_DIR` must contain `node_modules/.bin/{pnpm,aube}` and `bun/bin/bun`. npm comes from `PATH`,
and bnpm from `BNPM_BIN`.
