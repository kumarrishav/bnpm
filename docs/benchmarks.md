# Benchmarks

bnpm 0.3.3 on [vlt's benchmark suite](https://github.com/vltpkg/benchmarks), the one behind [benchmarks.vlt.io](https://benchmarks.vlt.io/package-managers/average). It has seven projects and 13 install scenarios. We added bnpm and ran every tool on the same type of machine.

::: info Who ran this
bnpm's author ran these tests on 29 December 2026. They are not vlt's published results. The [raw results and scripts](https://github.com/kumarrishav/bnpm/tree/main/bench/vlt/run2) are in the repository.
:::

## Average

The mean over all projects and scenarios, worked out the way vlt's site does it. Lower is faster.

| # | Tool | Average | Against npm |
|---|---|---|---|
| 1 | bnpm `--global-store` | 315 ms | 15.8× faster |
| 2 | bnpm | 494 ms | 10.1× faster |
| 3 | Bun | 649 ms | 7.7× faster |
| 4 | Deno | 810 ms | 6.1× faster |
| 5 | Aube | 910 ms | 5.5× faster |
| 6 | pnpm | 1.10 s | 4.5× faster |
| 7 | upm | 1.25 s | 4.0× faster |
| 8 | vlt | 1.29 s | 3.9× faster |
| 9 | Yarn 6 (rc) | 2.48 s | 2.0× faster |
| 10 | npm | 4.97 s | baseline |
| 11 | Yarn 4 | 5.76 s | 1.2× slower |
| 12 | Yarn 1 | 11.1 s | 2.2× slower |

`--global-store` is [opt-in](guide/layouts.md#global-store), because some bundlers don't work with it. The plain **bnpm** row is what you get by default.

::: info One project counts for a lot
Babylon.js is a very large monorepo, and makes up about 70% of Bun's total. Without it, the averages are 159 ms for bnpm with `--global-store`, 202 ms for bnpm and 221 ms for Bun.
:::

## By project

The mean over the 13 scenarios. The fastest time in each row is in **bold**.

| Project | bnpm | bnpm `--global-store` | Bun | Aube | pnpm | npm |
|---|---|---|---|---|---|---|
| Astro | 140 ms | **127 ms** | 164 ms | 345 ms | 336 ms | 2.20 s |
| Next.js | 232 ms | **196 ms** | 317 ms | 424 ms | 694 ms | 3.65 s |
| Vue | 160 ms | **142 ms** | 205 ms | 398 ms | 471 ms | 2.98 s |
| Nuxt | 248 ms | **150 ms** | 186 ms | 434 ms | 450 ms | 3.01 s |
| Svelte | 87 ms | 80 ms | **78 ms** | 188 ms | 192 ms | 1.07 s |
| Large | 348 ms | **257 ms** | 375 ms | 748 ms | 864 ms | 5.36 s |
| Babylon.js | 2.24 s | **1.25 s** | 3.22 s | 3.83 s | 4.69 s | 16.5 s |

bnpm's default time on Nuxt includes one run that stalled on a download for about 5 seconds ([#8](https://github.com/kumarrishav/bnpm/issues/8)).

## By scenario

The mean over six projects, leaving out Babylon.js so it doesn't hide the rest.

| Already in place, or action | bnpm | bnpm `--global-store` | Bun | Aube | pnpm | npm |
|---|---|---|---|---|---|---|
| No cache, no lockfile, no `node_modules` | 1.09 s | 1.01 s | **946 ms** | 2.01 s | 2.52 s | 16.4 s |
| Lockfile only | 871 ms | 630 ms | **566 ms** | 945 ms | 1.94 s | 4.39 s |
| Cache only | 106 ms | **19 ms** | 112 ms | 304 ms | 475 ms | 6.39 s |
| Cache and lockfile | 106 ms | **19 ms** | 93 ms | 81 ms | 274 ms | 3.12 s |
| Cache and lockfile, `ci` command | 105 ms | **19 ms** | 93 ms | 68 ms | 278 ms | 3.07 s |
| `node_modules` only | **2 ms** | **2 ms** | 864 ms | 703 ms | 32 ms | 2.05 s |
| Cache and `node_modules` | **2 ms** | **2 ms** | 31 ms | 43 ms | 31 ms | 873 ms |
| Lockfile and `node_modules` | **2 ms** | **2 ms** | 9 ms | 686 ms | 12 ms | 473 ms |
| Everything in place | **2 ms** | **2 ms** | 9 ms | 26 ms | 12 ms | 483 ms |
| Add a package with no dependencies | 177 ms | 177 ms | **55 ms** | 244 ms | 277 ms | 613 ms |
| Add a package that shares dependencies | 136 ms | 145 ms | **71 ms** | 283 ms | 284 ms | 662 ms |
| Remove the first package | 15 ms | 16 ms | **11 ms** | 52 ms | 151 ms | 514 ms |
| Remove the second package | 15 ms | 16 ms | **11 ms** | 49 ms | 230 ms | 542 ms |

The stalled Nuxt run also raises bnpm's "lockfile only" time. Without it, the mean is about 690 ms.

## First install, nothing cached

This is the slowest case, and the one where Bun is strongest.

| Project | bnpm | bnpm `--global-store` | Bun |
|---|---|---|---|
| Astro | 816 ms | 777 ms | **724 ms** |
| Next.js | 1.37 s | **1.32 s** | 1.43 s |
| Vue | 977 ms | **942 ms** | 954 ms |
| Nuxt | 978 ms | 949 ms | **772 ms** |
| Svelte | 477 ms | 364 ms | **334 ms** |
| Large | 1.94 s | 1.73 s | **1.46 s** |
| Babylon.js | **9.04 s** | 9.22 s | 10.7 s |

## Size of each tool

How much each package manager takes up itself, before it installs anything. Every tool is
installed the way the benchmark installs it (`npm install -g` into its own folder; bnpm from
its release archive), on a clean Ubuntu 24.04 container on arm64. `--version` is the mean of
30 runs, a measure of start-up cost.

| Tool | Version | On disk | Needs Node.js | `--version` |
|---|---|---|---|---|
| bnpm | 0.3.3 | 1.6 MB | no | 0.7 ms |
| Bun | 1.5.0 | 142.6 MB | no | 0.9 ms |
| Deno | 2.9.10 | 87.7 MB | no | 2.3 ms |
| Aube | 2.14.0 | 61.2 MB | no | 3.4 ms |
| pnpm | 12.31.0 | 58.4 MB | no | 22.4 ms |
| npm | 12.2.3 | 12.5 MB | yes | 69.3 ms |
| vlt | 1.10.1 | 11.3 MB | yes | 75.7 ms |
| Yarn 1 | 1.22.22 | 5.3 MB | yes | 129 ms |
| Yarn 4 | 4.19.0 | 4.2 MB | yes | 236.5 ms |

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

- **Adding a package** takes about three times as long as Bun, almost all of it waiting for the network ([#7](https://github.com/kumarrishav/bnpm/issues/7)).
- **First installs** are slower than Bun on Astro, Nuxt, Svelte and Large, in both layouts ([#10](https://github.com/kumarrishav/bnpm/issues/10)).
- **Warm installs with a lockfile**, in the default layout, are slightly slower than Bun ([#9](https://github.com/kumarrishav/bnpm/issues/9)). bnpm hard-links every file into the project. `--global-store` avoids that.
- **Memory:** in the [0.3.1 tests](benchmarks-starter-apps.md), most cold installs peaked at 2 to 3 times Bun's memory, because bnpm unpacks whole packages in memory. `BNPM_LOW_MEMORY=1` lowers that by about 20% and is about 5% slower.

## Why bnpm is fast

- **It is a native program.** npm has to start Node.js before it does any work.
- **It downloads less.** It asks for the short form of each package's data, keeps it for 5 minutes, and then checks whether it changed.
- **It does several things at once.** Packages are unpacked and linked while others are still downloading over shared HTTP/2 connections.
- **It skips work.** If nothing has changed, it stops after a quick check: about 2 ms on most of these projects, and 21 ms on Babylon.js.
- **It links without searching folders.** bnpm saves a list of each package's files when it unpacks it, and uses that list later.
- **With `--global-store`, it makes only links.** Warm installs took 6 to 43 ms on six of the projects, and about 190 ms on Babylon.js.

[Architecture](architecture.md) has the details.

## Method

- **Machines:** AWS EC2 m7i-flex.large (2 vCPU, 8 GB, x86-64), Ubuntu 24.04. vlt's site uses 4-core arm64 machines, so compare rankings with it, not times.
- **Versions:** bnpm 0.3.3, Bun 1.5.0, Deno 2.9.10, Aube 2.14.0, pnpm 12.31.0, upm 1.5.1, vlt 1.10.1, npm 12.2.3, Yarn 1.22.22, 4.19.0 and 6.0.0-rc.20.
- **Registry:** every tool used registry.npmjs.org. vlt's own site runs vlt with its own registry, so its times there differ.
- **Settings:** vlt's own hyperfine settings and cleanup between runs. No tool failed a run.
- **Cached choices:** with a cache but no lockfile, bnpm may reuse the versions it picked for the same `package.json` in the last 5 minutes. That is its normal behavior.

## Older results

- [Ten starter apps, bnpm 0.3.1](benchmarks-starter-apps.md)
- [The first run on vlt's suite, bnpm 0.3.1](https://github.com/kumarrishav/bnpm/tree/v0.4.3/bench/vlt), which found the workspace bugs fixed in 0.3.2
