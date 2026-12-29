---
layout: home
title: bnpm
titleTemplate: A Node.js package manager written in Blood
hero:
  name: bnpm
  text: A fast Node.js package manager, written in Blood
  tagline: Works with the package.json you already have. Checks every download, and blocks dependency install scripts by default.
  actions:
    - theme: brand
      text: Get started
      link: /guide/getting-started
    - theme: alt
      text: All commands
      link: /commands
features:
  - title: Fast when the cache is warm
    details: With --global-store, most starter apps install in 12 to 50 ms. When nothing has changed, bnpm install returns in a few milliseconds.
    link: /benchmarks
    linkText: See the numbers
  - title: Careful with what it downloads
    details: Integrity is checked before anything is unpacked. Dependency install scripts run only for packages you trust.
    link: /security
    linkText: Security model
  - title: Familiar to use
    details: The commands match npm and pnpm. It reads .npmrc and pnpm-workspace.yaml, and supports workspaces, catalogs, overrides and patches.
    link: /guide/migrate
    linkText: Move a project over
---

::: warning Experimental: not for production use
bnpm is pre-alpha, and so is [Blood](https://github.com/anomalyco/blood), the language it is written in. Neither has had a security audit. Keep npm, pnpm or Bun for production builds.
:::

## Install

```sh
curl -fsSL https://raw.githubusercontent.com/kumarrishav/bnpm/main/install.sh | sh
```

This works on macOS (Apple Silicon) and Linux (x86-64 and arm64). See [Getting started](/guide/getting-started) for what each platform needs.

## How it compares

<BenchBars />

These are sums of median times from bnpm 0.3.1, with each tool in its fastest mode. For bnpm that is `--global-store`, which is opt-in. In default mode, Bun is ahead on many of these tests. The [benchmarks page](/benchmarks) has every project, mode and caveat.
