# Benchmarks

bnpm compared with Bun 1.5.0 (default and global-store modes), pnpm 12.31.0 (default and
global virtual store), Aube 2.14.0 and npm 11.8.0, on ten freshly scaffolded projects.

**Result: bnpm was fastest in 34 of 50 cells.** It was fastest in every warm, warm-with-lockfile and
no-op cell, usually by several times. There were two exceptions: on Next.js, Bun's opt-in global
store is faster, and that mode fails Next.js 16 builds (see below); on Vue warm-with-lockfile it
is a tie. On cold installs bnpm and Bun trade places. bnpm was fastest cold on Vite, Next.js,
Angular, Vue, Docusaurus and Expo; Bun was fastest with a lockfile on most projects. Most of
bnpm's gaps are under 100 ms.

> These numbers are for bnpm 0.3.0. There the global virtual store was the default layout,
> except for Next.js projects. It is opt-in now: use `--global-store` to reproduce the warm
> results. The default project-local layout trades some warm-install speed for working with
> every bundler (on Vite warm-with-lockfile: 46 ms against 10 ms with the global store and
> 39 ms for Bun).

Times are in milliseconds and are medians. In each cell the fastest tool is in **bold**. Each
summary cell shows bnpm against the fastest other tool.

| Project | Packages | Cold | Cold + lockfile | Warm | Warm + lockfile | No-op |
|---|---|---|---|---|---|---|
| Vite React | 173 | **718** vs 779 (Bun) | 350 vs **293** (Bun global store) | **13** vs 40 (Bun global store) | **12** vs 13 (Bun global store) | **4** vs 7 (Bun) |
| Next.js 15 | 331 | **1,938** vs 2,093 (Bun global store) | 1,923 vs **1,673** (Bun) | 139 vs **117** (Bun global store) | 138 vs **75** (Bun global store) | **5** vs 6 (Aube) |
| NestJS | 636 | 1,816 vs **1,705** (Bun) | 1,216 vs **1,158** (Bun) | **28** vs 71 (Bun global store) | **27** vs 37 (Bun global store) | **5** vs 12 (Bun) |
| Astro | 188 | 805 vs **738** (Bun) | 615 vs **548** (Bun) | **14** vs 31 (Bun global store) | **13** vs 21 (Bun global store) | **4** vs 7 (Bun) |
| SvelteKit | 52 | 1,105 vs **987** (Bun) | 906 vs **873** (Bun) | **646** vs 660 (Bun) | **638** vs 649 (Bun) | **4** vs 9 (Aube) |
| Angular | 503 | **1,668** vs 1,737 (Bun) | **883** vs 1,217 (Bun) | **26** vs 166 (Bun global store) | **26** vs 120 (Aube) | **6** vs 11 (Bun) |
| Vue | 336 | **1,165** vs 1,193 (Bun) | 687 vs **621** (Bun) | **19** vs 46 (Bun global store) | 18 vs **18** (Bun global store) | **4** vs 8 (Bun) |
| React Router | 185 | 734 vs **697** (Bun) | 414 vs **356** (Bun) | **12** vs 35 (Bun global store) | **12** vs 13 (Bun global store) | **4** vs 7 (Bun) |
| Docusaurus | 1176 | **2,703** vs 2,806 (Bun) | 1,973 vs **1,849** (Bun) | **47** vs 129 (Bun global store) | **47** vs 76 (Bun global store) | **8** vs 17 (pnpm) |
| Expo | 444 | **1,744** vs 1,910 (Bun) | 1,646 vs **1,642** (Bun) | **21** vs 126 (Bun global store) | **22** vs 115 (pnpm global store) | **5** vs 6 (Aube) |

## Method

- **Hosts.** Three identical AWS EC2 m7i-flex.large instances in us-east-2 (2 vCPU Intel Xeon
  Platinum 8488C, 8 GB RAM, gp3 EBS, Ubuntu 24.04), each set up by the same script and
  running nothing else. Each machine ran one main app plus two or three new projects. Node
  24.13.1. bnpm commit `e7a127a`. Later commits add features and fixes, plus one metadata heuristic that measured within noise.
- **Projects.** Each was generated on the instance by its official scaffolder in generate-only
  mode: create-vite (react-ts), create-next-app 15, Nest CLI 11, create-astro (minimal),
  `sv create` (SvelteKit minimal), Angular CLI 20, create-vue, create-react-router,
  create-docusaurus (classic) and create-expo-app (blank-typescript). Every one of them builds
  after a bnpm install (Expo has no build script). So does a Turborepo monorepo with two
  Next.js 16 apps.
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
  latency. For example, bnpm's cold-with-lockfile runs on Next.js were 1.5–2.2 s, and Bun's
  1.2–2.2 s. Earlier runs of nearly the same build put bnpm ahead in some cold cells it loses
  here, and the reverse. Treat cold differences under about 10% as a tie.

## What the numbers say

- **Warm and no-op installs** are where bnpm's design pays off. A global virtual store keyed by
  dependency-closure hash makes a warm install a few thousand symlinks. The no-op check reads
  one file and starts no threads.
- **Cold installs** on 2 vCPUs are CPU-bound for every tool: plain curl fetches the Next.js
  app's 103 MB of tarballs in about 0.3 s. bnpm and Bun use similar total CPU. bnpm's remaining
  gaps come from metadata latency (version documents and `/latest` come from the registry's
  origin at about 130 ms; packuments come from its CDN at about 35 ms), the system OpenSSL 3.0
  (Bun embeds BoringSSL) and one extra copy of each tarball.
- **Memory.** bnpm's peak memory on cold installs is 2–3x Bun's, because it inflates whole
  tarballs in memory, which is faster than streaming. `BNPM_LOW_MEMORY=1` trades about 5% speed
  for about 20% less peak memory on Next.js. Warm installs use 8–10 MB.
- **Next.js and global stores.** Turbopack (`next build` in Next.js 16, and `next dev
  --turbopack`) bundles only modules whose real path is inside the project. bnpm therefore
  installs Next.js projects with its project-local layout. Bun's global-store mode does not,
  and on a Next.js 16 monorepo its `next build` fails with "Can't resolve '@swc/helpers/...'".
  Its faster warm times on the Next.js app come with that limitation.

## Results by project

### Vite React

A fresh Vite + React + TypeScript app from create-vite (react-ts template).

| Tool | Cold | Cold + lockfile | Warm | Warm + lockfile | No-op |
|---|---|---|---|---|---|
| bnpm | **718** | 350 | **13** | **12** | **4** |
| Bun | 779 | 293 | 68 | 40 | 7 |
| Bun global store | 886 | **293** | 40 | 13 | 7 |
| pnpm | 1,647 | 1,256 | 252 | 140 | 15 |
| pnpm global store | 1,544 | 1,170 | 176 | 67 | 15 |
| Aube | 1,108 | 655 | 346 | 66 | 16 |
| npm | 11.6 s | 2,523 | 4,541 | 1,501 | 371 |

CPU seconds (user + system) and peak memory, cold / cold + lockfile: bnpm 1.04 s, 262 MB / 0.49 s, 107 MB; Bun 1.35 s, 146 MB / 0.49 s, 43 MB. Installed packages: bnpm 173, Bun 173, npm 174.

### Next.js 15

A fresh Next.js 15 app from create-next-app: TypeScript, ESLint, Tailwind CSS, App Router.

| Tool | Cold | Cold + lockfile | Warm | Warm + lockfile | No-op |
|---|---|---|---|---|---|
| bnpm | **1,938** | 1,923 | 139 | 138 | **5** |
| Bun | 2,118 | **1,673** | 164 | 121 | 9 |
| Bun global store | 2,093 | 2,114 | **117** | **75** | 9 |
| pnpm | 5,234 | 4,520 | 902 | 377 | 14 |
| pnpm global store | 5,287 | 4,377 | 489 | 103 | 14 |
| Aube | 4,032 | 2,969 | 474 | 232 | 6 |
| npm | 20.5 s | 9,108 | 9,821 | 6,221 | 481 |

CPU seconds (user + system) and peak memory, cold / cold + lockfile: bnpm 2.87 s, 541 MB / 2.19 s, 495 MB; Bun 3.18 s, 212 MB / 1.71 s, 128 MB. Installed packages: bnpm 331, Bun 328, npm 334.

### NestJS

A fresh NestJS 11 API from the Nest CLI: Express, Jest, ESLint, Prettier, TypeScript.

| Tool | Cold | Cold + lockfile | Warm | Warm + lockfile | No-op |
|---|---|---|---|---|---|
| bnpm | 1,816 | 1,216 | **28** | **27** | **5** |
| Bun | **1,705** | **1,158** | 209 | 180 | 12 |
| Bun global store | 1,871 | 2,019 | 71 | 37 | 13 |
| pnpm | 3,235 | 2,390 | 880 | 424 | 14 |
| pnpm global store | 3,395 | 2,143 | 431 | 140 | 14 |
| Aube | 2,439 | 1,695 | 362 | 85 | 37 |
| npm | 24.0 s | 7,496 | 10.4 s | 4,929 | 642 |

CPU seconds (user + system) and peak memory, cold / cold + lockfile: bnpm 1.73 s, 272 MB / 1.07 s, 106 MB; Bun 2.19 s, 159 MB / 1.17 s, 55 MB. Installed packages: bnpm 636, Bun 630, npm 634.

### Astro

A fresh Astro site from create-astro (minimal template). New project: 3 rounds.

| Tool | Cold | Cold + lockfile | Warm | Warm + lockfile | No-op |
|---|---|---|---|---|---|
| bnpm | 805 | 615 | **14** | **13** | **4** |
| Bun | **738** | **548** | 76 | 67 | 7 |
| Bun global store | 918 | 683 | 31 | 21 | 7 |
| pnpm | 2,111 | 1,714 | 373 | 196 | 18 |
| pnpm global store | 2,718 | 2,100 | 204 | 74 | 18 |
| Aube | 1,562 | 1,013 | 276 | 36 | 15 |
| npm | 13.8 s | 5,002 | 5,460 | 3,048 | 385 |

CPU seconds (user + system) and peak memory, cold / cold + lockfile: bnpm 1.25 s, 239 MB / 0.95 s, 195 MB; Bun 1.18 s, 93 MB / 0.99 s, 83 MB. Installed packages: bnpm 188, Bun 188, npm 203.

### SvelteKit

A fresh SvelteKit app from sv create (minimal, TypeScript). Its own prepare script (svelte-kit sync) runs on every install, for every tool. New project: 3 rounds.

| Tool | Cold | Cold + lockfile | Warm | Warm + lockfile | No-op |
|---|---|---|---|---|---|
| bnpm | 1,105 | 906 | **646** | **638** | **4** |
| Bun | **987** | **873** | 660 | 649 | 629 |
| Bun global store | 1,036 | 874 | 666 | 661 | 638 |
| pnpm | 1,460 | 1,570 | 766 | 711 | 14 |
| pnpm global store | 1,485 | 1,535 | 749 | 683 | 14 |
| Aube | 1,267 | 1,009 | 873 | 663 | 9 |
| npm | 7,153 | 2,537 | 3,413 | 1,845 | 933 |

CPU seconds (user + system) and peak memory, cold / cold + lockfile: bnpm 1.51 s, 196 MB / 1.30 s, 160 MB; Bun 1.45 s, 161 MB / 1.29 s, 161 MB. Installed packages: bnpm 52, Bun 52, npm 54.

### Angular

A fresh Angular 20 app from ng new (defaults). New project: 3 rounds.

| Tool | Cold | Cold + lockfile | Warm | Warm + lockfile | No-op |
|---|---|---|---|---|---|
| bnpm | **1,668** | **883** | **26** | **26** | **6** |
| Bun | 1,737 | 1,217 | 264 | 242 | 11 |
| Bun global store | 1,948 | 1,640 | 166 | 142 | 12 |
| pnpm | 3,630 | 2,641 | 684 | 440 | 14 |
| pnpm global store | 3,823 | 2,492 | 402 | 140 | 15 |
| Aube | 3,263 | 2,194 | 447 | 120 | 34 |
| npm | 22.5 s | 7,259 | 9,204 | 4,608 | 602 |

CPU seconds (user + system) and peak memory, cold / cold + lockfile: bnpm 2.18 s, 308 MB / 1.41 s, 158 MB; Bun 2.15 s, 116 MB / 1.52 s, 74 MB. Installed packages: bnpm 503, Bun 487, npm 491.

### Vue

A fresh Vue 3 app from create-vue: TypeScript, Router, Pinia, Vitest, ESLint. New project: 3 rounds.

| Tool | Cold | Cold + lockfile | Warm | Warm + lockfile | No-op |
|---|---|---|---|---|---|
| bnpm | **1,165** | 687 | **19** | 18 | **4** |
| Bun | 1,193 | **621** | 97 | 68 | 8 |
| Bun global store | 1,453 | 892 | 46 | **18** | 9 |
| pnpm | 2,615 | 1,937 | 499 | 282 | 18 |
| pnpm global store | 2,650 | 1,993 | 321 | 93 | 17 |
| Aube | 1,669 | 1,230 | 346 | 55 | 21 |
| npm | 20.5 s | 5,051 | 9,918 | 2,802 | 474 |

CPU seconds (user + system) and peak memory, cold / cold + lockfile: bnpm 1.61 s, 336 MB / 0.97 s, 175 MB; Bun 1.78 s, 160 MB / 0.93 s, 71 MB. Installed packages: bnpm 336, Bun 335, npm 339.

### React Router

A fresh React Router 7 framework app from create-react-router. New project: 3 rounds.

| Tool | Cold | Cold + lockfile | Warm | Warm + lockfile | No-op |
|---|---|---|---|---|---|
| bnpm | 734 | 414 | **12** | **12** | **4** |
| Bun | **697** | **356** | 65 | 41 | 7 |
| Bun global store | 842 | 392 | 35 | 13 | 7 |
| pnpm | 1,498 | 1,372 | 252 | 141 | 14 |
| pnpm global store | 1,521 | 1,321 | 159 | 63 | 14 |
| Aube | 1,193 | 619 | 407 | 33 | 14 |
| npm | 12.2 s | 2,997 | 4,694 | 1,766 | 365 |

CPU seconds (user + system) and peak memory, cold / cold + lockfile: bnpm 1.11 s, 283 MB / 0.63 s, 159 MB; Bun 1.24 s, 111 MB / 0.62 s, 51 MB. Installed packages: bnpm 185, Bun 181, npm 184.

### Docusaurus

A fresh Docusaurus site (classic template, TypeScript): about 1,200 packages. New project: 3 rounds.

| Tool | Cold | Cold + lockfile | Warm | Warm + lockfile | No-op |
|---|---|---|---|---|---|
| bnpm | **2,703** | 1,973 | **47** | **47** | **8** |
| Bun | 2,806 | **1,849** | 291 | 230 | 19 |
| Bun global store | 3,981 | 2,476 | 129 | 76 | 22 |
| pnpm | 5,916 | 4,459 | 1,994 | 701 | 17 |
| pnpm global store | 5,963 | 4,779 | 641 | 238 | 18 |
| Aube | 6,028 | 3,323 | 693 | 158 | 70 |
| npm | 38.8 s | 10.5 s | 15.7 s | 6,461 | 1,163 |

CPU seconds (user + system) and peak memory, cold / cold + lockfile: bnpm 3.07 s, 439 MB / 1.89 s, 224 MB; Bun 3.49 s, 191 MB / 1.75 s, 118 MB. Installed packages: bnpm 1176, Bun 1163, npm 1175.

### Expo

A fresh Expo (React Native) app, blank TypeScript template. New project: 3 rounds.

| Tool | Cold | Cold + lockfile | Warm | Warm + lockfile | No-op |
|---|---|---|---|---|---|
| bnpm | **1,744** | 1,646 | **21** | **22** | **5** |
| Bun | 1,910 | **1,642** | 292 | 321 | 9 |
| Bun global store | 2,237 | 1,831 | 126 | 136 | 11 |
| pnpm | 4,960 | 3,865 | 1,209 | 400 | 13 |
| pnpm global store | 4,540 | 4,022 | 448 | 115 | 14 |
| Aube | 3,234 | 2,370 | 524 | 326 | 6 |
| npm | 21.0 s | 8,736 | 10.6 s | 5,341 | 522 |

CPU seconds (user + system) and peak memory, cold / cold + lockfile: bnpm 2.54 s, 407 MB / 1.97 s, 308 MB; Bun 2.53 s, 193 MB / 1.87 s, 180 MB. Installed packages: bnpm 444, Bun 443, npm 445.

## Reproduce

The harness is in [`bench/`](../bench): `bench.mjs` runs the round-robin benchmark for one
project folder, and `report.mjs` renders the HTML report. The raw results are in
`bench/results/`.

```sh
cd bench
TOOLS_DIR=/path/to/tools RUNS=5 node bench.mjs <project-folder>   # writes results-<project>.json
```

`TOOLS_DIR` must contain `node_modules/.bin/{pnpm,aube}` and `bun/bin/bun`. npm comes from `PATH`,
and bnpm from `BNPM_BIN`.
