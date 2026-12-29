# Move from npm, pnpm or Bun

bnpm reads your existing `package.json`, `.npmrc` and `pnpm-workspace.yaml`, so most projects need no edits.

## Try it

Keep your current lockfile until you are happy with the result.

```sh
rm -rf node_modules
bnpm install
bnpm run build
bnpm run test
```

::: warning Your old lockfile is not imported
bnpm does not read `package-lock.json`, `pnpm-lock.yaml`, `yarn.lock` or `bun.lock`. The first install picks versions again from the ranges in `package.json`, so some packages may be newer than before. Run your tests before you switch.
:::

To go back, delete `node_modules` and `bnpm-lock.json`, then install with your old tool.

## Coming from npm

- **Undeclared imports can fail.** npm puts every package at the top of `node_modules`, so code can import packages it never listed. bnpm's default layout does not allow that. Add the missing package with `bnpm add`, or use the [hoisted layout](/guide/layouts#hoisted).
- **Install scripts are blocked.** npm runs every dependency's install script. bnpm runs only the ones [you trust](/guide/install-scripts).
- `overrides` works as it does in npm, including nested overrides.

## Coming from pnpm

- The default layout is the same idea as pnpm's: isolated, with only your direct dependencies at the top.
- These settings carry over: `packages`, `catalog`, `catalogs`, `nodeLinker: hoisted` and `minimumReleaseAge` from `pnpm-workspace.yaml`, and `overrides`, `onlyBuiltDependencies` and `patchedDependencies` from the `pnpm` field in `package.json`.
- bnpm does not create separate copies of a package for different peer dependency versions.
- `bnpm --filter <name> add <pkg>` does not work like pnpm's. See [Workspaces](/guide/workspaces#add-a-dependency-to-a-member).

## Coming from Bun

- `trustedDependencies`, `patchedDependencies` and catalogs in `workspaces` carry over.
- Bun also trusts a built-in list of popular packages to run install scripts. bnpm has no such list, so you may need to add a few to `trustedDependencies`.
- bnpm only manages packages. You still need Node.js, or Bun itself, to run your code.

## What is missing

- Windows support
- Separate package copies per peer dependency version
- Provenance when publishing
- npm's `npm_config_*` variables for `.npmrc` settings in scripts
