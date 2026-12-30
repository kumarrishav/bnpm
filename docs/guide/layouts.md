# node_modules layouts

bnpm can arrange `node_modules` in three ways. The default suits most projects.

| Layout | Turn it on | Best for |
|---|---|---|
| Isolated | Default | Most projects, and every bundler |
| Global store | `--global-store` | The fastest warm installs |
| Hoisted | `--linker hoisted` | Tools that expect npm's flat folder |

## Isolated

Each package sees only the dependencies it declares. Files are cloned from the store on macOS (and on Linux file systems that support it) and hard-linked on ext4, so projects share disk space. [`package-import-method`](/configuration#how-packages-are-copied-into-node-modules) changes this.

```sh
bnpm install
```

## Global store

Packages live once in a store that all your projects share, and `node_modules` holds only symlinks to them.

```sh
bnpm install --global-store
```

To make it the default for a project, add this to `.npmrc`:

```ini
global-virtual-store=true
```

::: warning Some bundlers refuse files outside the project
Turbopack is one, so don't use the global store for Next.js 16 builds or `next dev --turbopack`.
:::

Projects that run trusted install scripts or apply patches always use the isolated layout. That way one project can never change a package that another project shares.

## Hoisted

A flat folder with the same placement npm uses.

```sh
bnpm install --linker hoisted
```

Or in `.npmrc`:

```ini
node-linker=hoisted
```

## Switch layouts

Install again with the new setting. bnpm records the layout it was asked for and relinks when it changes, whether the setting comes from a flag, `.npmrc`, `BNPM_GLOBAL_STORE` or `pnpm-workspace.yaml`:

```sh
bnpm install --global-store      # into the global store
bnpm install --no-global-store   # back to the project-local layout
```

In bnpm 0.3.3 and earlier, turning the global store on or off did nothing while `node_modules` existed. Delete `node_modules` first on those versions.
