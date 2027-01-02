# Getting started

bnpm installs npm packages for Node.js projects. It is a single native binary, so you need Node.js only to run your project.

::: warning
bnpm is experimental. Try it on projects where a bug would not hurt you.
:::

## Install bnpm

```sh
curl -fsSL https://raw.githubusercontent.com/kumarrishav/bnpm/main/install.sh | sh
```

The script puts `bnpm` and `bnpx` (short for `bnpm dlx`) in `~/.bnpm/bin`. Add that folder to your `PATH`:

```sh
export PATH="$HOME/.bnpm/bin:$PATH"
```

Then check that it works:

```console
$ bnpm --version
bnpm 0.4.2 (blood)
```

### Platforms

| Platform | What it needs |
|---|---|
| macOS, Apple Silicon | Nothing extra |
| Linux, x86-64 or arm64 | glibc 2.38 or newer (Ubuntu 24.04, Debian 13, Fedora 39), plus `libcurl4`, `libssl3` and `zlib` |

There is no Windows or Intel Mac build. On older Linux distributions, [build from source](https://github.com/kumarrishav/bnpm#build-from-source).

### Installer options

| Variable | Effect |
|---|---|
| `BNPM_INSTALL` | The folder to install into. The default is `~/.bnpm/bin`. |
| `BNPM_VERSION` | A release tag to install, such as `v0.4.2`. The default is the latest release. |

To upgrade, run the installer again. To uninstall, delete `~/.bnpm` and the [store](/cli/store).

## Install a project

In a folder with a `package.json`:

```sh
bnpm install
```

bnpm writes `bnpm-lock.json`. Commit it, so everyone installs the same versions.

Starting from nothing:

```console
$ bnpm init
$ bnpm add express
Packages: 68 (68 downloaded, 0 from store)
Done in 536ms
```

## Everyday commands

```sh
bnpm add zod              # add a dependency
bnpm add -D typescript    # add a dev dependency
bnpm remove zod           # remove one
bnpm run build            # run a script; "bnpm build" works too
bnpm exec tsc --noEmit    # run a binary from node_modules
bnpm dlx cowsay hi        # run a package without adding it
```

## Next steps

- [Move an existing project](/guide/migrate) from npm, pnpm or Bun.
- [Choose a layout](/guide/layouts), including the faster global store.
- [See every command](/commands) next to its npm, pnpm and Bun equivalent.
