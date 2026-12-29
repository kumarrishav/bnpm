# node_modules layouts

bnpm can arrange `node_modules` in three ways. The default suits most projects.

| Layout | Turn it on | Best for |
|---|---|---|
| Isolated | Default | Most projects, and every bundler |
| Global store | `--global-store` | The fastest warm installs |
| Hoisted | `--linker hoisted` | Tools that expect npm's flat folder |

## Isolated

Each package sees only the dependencies it declares. Files are hard-linked from the store on Linux and cloned on macOS, so projects share disk space.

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

Delete `node_modules` before you turn the global store on or off. Otherwise bnpm 0.3.3 reports "Already up to date" and keeps the old layout.

```sh
rm -rf node_modules
bnpm install --global-store
```
