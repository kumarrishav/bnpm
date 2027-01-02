# Benchmarks

bnpm 0.4.4 on [vlt's benchmark suite](https://github.com/vltpkg/benchmarks), the one behind [benchmarks.vlt.io](https://benchmarks.vlt.io/package-managers/average). It has seven projects and 13 install scenarios. We added bnpm and ran every tool on the same type of machine.

::: info Who ran this
bnpm's author ran these tests on 2 January 2027. They are not vlt's published results. The [raw results and scripts](https://github.com/kumarrishav/bnpm/tree/main/bench/vlt/run5) are in the repository, with a [comparison against the previous run](https://github.com/kumarrishav/bnpm/tree/main/bench/vlt/run5#run-2-033-to-run-5-044) (bnpm 0.3.3).
:::

## Average

The mean over all projects and scenarios, worked out the way vlt's site does it. Lower is faster.

| # | Tool | Average | Against npm |
|---|---|---|---|
| 1 | bnpm `--global-store` | 345 ms | 15.8× faster |
| 2 | bnpm | 596 ms | 9.1× faster |
| 3 | Bun | 679 ms | 8.0× faster |
| 4 | Deno | 821 ms | 6.6× faster |
| 5 | Aube | 932 ms | 5.8× faster |
| 6 | pnpm | 1.13 s | 4.8× faster |
| 7 | upm | 1.28 s | 4.3× faster |
| 8 | vlt | 1.37 s | 4.0× faster |
| 9 | Yarn 6 (rc) | 2.65 s | 2.1× faster |
| 10 | npm | 5.45 s | baseline |
| 11 | Yarn 4 | 6.04 s | 1.1× slower |
| 12 | Yarn 1 | 11.6 s | 2.1× slower |

`--global-store` is [opt-in](guide/layouts.md#global-store), because some bundlers don't work with it. The plain **bnpm** row is what you get by default.

::: info One project counts for a lot
Babylon.js is a very large monorepo, and makes up about 70% of Bun's total. Without it, the averages are 143 ms for bnpm with `--global-store`, 174 ms for bnpm and 236 ms for Bun.
:::

## By project

The mean over the 13 scenarios. The fastest time in each row is in **bold**.

| Project | bnpm | bnpm `--global-store` | Bun | Aube | pnpm | npm |
|---|---|---|---|---|---|---|
| Astro | 118 ms | **100 ms** | 180 ms | 361 ms | 322 ms | 2.40 s |
| Next.js | 207 ms | **179 ms** | 310 ms | 408 ms | 689 ms | 3.83 s |
| Vue | 159 ms | **135 ms** | 236 ms | 465 ms | 553 ms | 3.67 s |
| Nuxt | 156 ms | **136 ms** | 189 ms | 442 ms | 473 ms | 3.58 s |
| Svelte | 49 ms | **48 ms** | 74 ms | 261 ms | 144 ms | 1.01 s |
| Large | 356 ms | **258 ms** | 425 ms | 842 ms | 922 ms | 6.28 s |
| Babylon.js | 3.13 s | **1.56 s** | 3.34 s | 3.75 s | 4.82 s | 17.4 s |

Babylon.js has members on React 18 and on React 19. bnpm gives each group its own copy of the packages that depend on React, as pnpm does, so it installs 1,723 packages there. In the default layout every file of those copies is linked into the project, which is why bnpm's default is slower there than `--global-store`.

## By scenario

The mean over six projects, leaving out Babylon.js so it doesn't hide the rest.

| Already in place, or action | bnpm | bnpm `--global-store` | Bun | Aube | pnpm | npm |
|---|---|---|---|---|---|---|
| No cache, no lockfile, no `node_modules` | 1.06 s | **999 ms** | 1.02 s | 2.18 s | 2.47 s | 20.4 s |
| Lockfile only | 683 ms | **613 ms** | 624 ms | 980 ms | 2.10 s | 4.83 s |
| Cache only | 120 ms | **21 ms** | 123 ms | 319 ms | 516 ms | 6.99 s |
| Cache and lockfile | 118 ms | **20 ms** | 100 ms | 91 ms | 287 ms | 3.22 s |
| Cache and lockfile, `ci` command | 114 ms | **20 ms** | 96 ms | 69 ms | 279 ms | 3.18 s |
| `node_modules` only | **3 ms** | **3 ms** | 909 ms | 738 ms | 32 ms | 2.07 s |
| Cache and `node_modules` | **3 ms** | **3 ms** | 32 ms | 45 ms | 30 ms | 884 ms |
| Lockfile and `node_modules` | **2 ms** | **2 ms** | 9 ms | 732 ms | 12 ms | 489 ms |
| Everything in place | **2 ms** | **2 ms** | 9 ms | 27 ms | 12 ms | 505 ms |
| Add a package with no dependencies | 67 ms | 69 ms | **58 ms** | 437 ms | 296 ms | 640 ms |
| Add a package that shares dependencies | 67 ms | 69 ms | **58 ms** | 297 ms | 296 ms | 680 ms |
| Remove the first package | 16 ms | 18 ms | **11 ms** | 52 ms | 158 ms | 530 ms |
| Remove the second package | 16 ms | 17 ms | **11 ms** | 55 ms | 241 ms | 562 ms |

## First install, nothing cached

This is the slowest case, and the one where Bun is strongest.

| Project | bnpm | bnpm `--global-store` | Bun |
|---|---|---|---|
| Astro | 730 ms | **694 ms** | 744 ms |
| Next.js | 1.30 s | **1.26 s** | 1.38 s |
| Vue | 1.06 s | **970 ms** | 1.10 s |
| Nuxt | 1.02 s | 1.01 s | **871 ms** |
| Svelte | 294 ms | **293 ms** | 300 ms |
| Large | 1.93 s | 1.77 s | **1.75 s** |
| Babylon.js | 12.3 s | 11.5 s | **11.2 s** |

## Size of each tool

How much each package manager takes up itself, before it installs anything. Every tool is
installed the way the benchmark installs it (`npm install -g` into its own folder; bnpm from
its release archive), on a clean Ubuntu 24.04 container on arm64. `--version` is the mean of
30 runs, a measure of start-up cost.

| Tool | Version | On disk | Needs Node.js | `--version` |
|---|---|---|---|---|
| bnpm | 0.4.4 | 1.9 MB | no | 0.9 ms |
| Bun | 1.5.0 | 142.6 MB | no | 1.3 ms |
| Deno | 2.9.10 | 87.7 MB | no | 3.2 ms |
| Aube | 2.14.0 | 61.2 MB | no | 4.1 ms |
| pnpm | 12.31.0 | 58.4 MB | no | 22 ms |
| npm | 12.2.3 | 12.5 MB | yes | 72.6 ms |
| vlt | 1.10.1 | 11.3 MB | yes | 77.6 ms |
| Yarn 1 | 1.22.22 | 5.3 MB | yes | 131.1 ms |
| Yarn 4 | 4.19.0 | 4.2 MB | yes | 192.7 ms |

- Tools marked "yes" also need Node.js, which took 228 MB (v26.15.1). npm comes with it.
- Bun and Deno are whole JavaScript runtimes, not only package managers. pnpm 12 and Aube
  are native programs that need no Node.js to run (pnpm before 12 was JavaScript).
- bnpm is small partly because it uses the system's libraries instead of carrying its own:
  on Linux, libcurl (HTTP/2 and TLS), OpenSSL's libcrypto and zlib, which most
  distributions already have. Minimal containers may need `libcurl4` installed.
- Yarn 6 (rc) and upm are not measured. Reproduce with
  [`bench/size.sh`](https://github.com/kumarrishav/bnpm/blob/main/bench/size.sh); the
  numbers are in [`bench/results/size.json`](https://github.com/kumarrishav/bnpm/blob/main/bench/results/size.json).

## Where bnpm is slower

- **Adding or removing a package** is 5 to 10 ms slower than Bun on most projects, and 25 to 45 ms slower on Babylon.js (up to 145 ms with `--global-store`) ([#7](https://github.com/kumarrishav/bnpm/issues/7)).
- **First installs** are slower than Bun on Nuxt, Large and Babylon.js ([#10](https://github.com/kumarrishav/bnpm/issues/10)).
- **Warm installs with a lockfile**, in the default layout, are slower than Bun: about 115 ms against 100 ms, and 6.4 to 7.0 s against 5.7 to 5.9 s on Babylon.js ([#9](https://github.com/kumarrishav/bnpm/issues/9)). bnpm hard-links every file into the project. `--global-store` avoids that.
- **Memory:** in the [0.3.1 tests](benchmarks-starter-apps.md), most cold installs peaked at 2 to 3 times Bun's memory, because bnpm unpacks whole packages in memory. `BNPM_LOW_MEMORY=1` lowers that by about 20% and is about 5% slower.

## Why bnpm is fast

- **It is a native program.** npm has to start Node.js before it does any work.
- **It downloads less.** It asks for the short form of each package's data, keeps it for 5 minutes, and then checks whether it changed.
- **It does several things at once.** Packages are unpacked and linked while others are still downloading over shared HTTP/2 connections.
- **It skips work.** If nothing has changed, it stops after a quick check: about 2 ms on most of these projects, and 20 ms on Babylon.js.
- **It links without searching folders.** bnpm saves a list of each package's files when it unpacks it, and uses that list later.
- **With `--global-store`, it makes only links.** Warm installs took 6 to 47 ms on six of the projects, and 94 to 153 ms on Babylon.js.

[Architecture](architecture.md) has the details.

## Method

- **Machines:** AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64), Ubuntu 24.04. vlt's site uses 4-core arm64 machines, so compare rankings with it, not times.
- **Versions:** bnpm 0.4.4 (0.4.3 on the six projects other than Babylon.js; 0.4.4 changes only workspace linking), Bun 1.5.0, Deno 2.9.10, Aube 2.14.0, pnpm 12.31.0, upm 1.5.1, vlt 1.10.1, npm 12.2.3, Yarn 1.22.22, 4.19.0 and 6.0.0-rc.20.
- **Registry:** every tool used registry.npmjs.org. vlt's own site runs vlt with its own registry, so its times there differ.
- **Settings:** vlt's own hyperfine settings and cleanup between runs. No tool failed a run.
- **Cached choices:** with a cache but no lockfile, bnpm may reuse the versions it picked for the same `package.json` in the last 5 minutes. That is its normal behavior.

## Older results

- [vlt's suite with bnpm 0.3.3 (run 2)](https://github.com/kumarrishav/bnpm/tree/main/bench/vlt/run2)
- [Ten starter apps, bnpm 0.3.1](benchmarks-starter-apps.md)
- [The first run on vlt's suite, bnpm 0.3.1](https://github.com/kumarrishav/bnpm/tree/v0.4.3/bench/vlt), which found the workspace bugs fixed in 0.3.2
