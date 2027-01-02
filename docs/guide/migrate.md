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

### Your old lockfile is imported

When there is no `bnpm-lock.json` yet, the first `bnpm install` reads your old lockfile and
keeps the versions it recorded, so switching does not upgrade anything:

```console
$ bnpm install
Importing versions from package-lock.json (1342 packages)
```

bnpm reads, in this order, `package-lock.json` (or `npm-shrinkwrap.json`, lockfile versions 1
to 3), `pnpm-lock.yaml` (versions 5 to 9), `bun.lock` and `yarn.lock` (Yarn 1 and Yarn 2+). The
old lockfile is left as it is; delete it once you have switched. Run `bnpm import` to do the
same on purpose, for example to start over from the old lockfile when a `bnpm-lock.json`
already exists.

A version that no longer fits `package.json` (because a range was changed since the old
lockfile was written) is resolved again, and bnpm names those packages in a warning.
Dependencies from git, tarball URLs and local folders are resolved as usual. Bun's binary
`bun.lockb` is not read: run `bun install --save-text-lockfile` first to get a `bun.lock`.

`bnpm ci` needs a `bnpm-lock.json`, so run `bnpm install` (or `bnpm import`) once and commit
the result before you switch CI.

To go back, delete `node_modules` and `bnpm-lock.json`, then install with your old tool.

## Coming from npm

- **Undeclared imports can fail.** npm puts every package at the top of `node_modules`, so code can import packages it never listed. bnpm's default layout does not allow that. Add the missing package with `bnpm add`, or use the [hoisted layout](/guide/layouts#hoisted).
- **Install scripts are blocked.** npm runs every dependency's install script. bnpm runs only the ones [you trust](/guide/install-scripts).
- `overrides` works as it does in npm, including nested overrides.

## Coming from pnpm

- The default layout is the same idea as pnpm's: isolated, with only your direct dependencies at the top.
- These settings carry over: `packages`, `catalog`, `catalogs`, `nodeLinker: hoisted` and `minimumReleaseAge` from `pnpm-workspace.yaml`, and `overrides`, `onlyBuiltDependencies` and `patchedDependencies` from the `pnpm` field in `package.json`.
- Like pnpm, bnpm gives workspace members that use different versions of a peer dependency (React 18 in one, React 19 in another) their own copies of the packages that depend on it.

## Coming from Bun

- `trustedDependencies`, `patchedDependencies` and catalogs in `workspaces` carry over.
- Bun also trusts a built-in list of popular packages to run install scripts. bnpm has no such list, so you may need to add a few to `trustedDependencies`.
- bnpm only manages packages. You still need Node.js, or Bun itself, to run your code.

## What is missing

- Windows support
- Commands: `prune`, `rebuild`, `dedupe`, `config`, `login` / `whoami`, `view` / `info`, `search`, and `version <bump>`
- Provenance when publishing
- npm's `npm_config_*` variables for `.npmrc` settings in scripts
