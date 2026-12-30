# Install scripts

Some packages run a script when they are installed, usually to compile code or download a binary. These scripts can run anything on your machine, so bnpm skips them unless you trust the package.

When it skips one, it tells you:

```console
$ bnpm add -D esbuild
Ignored build scripts: esbuild.
  Add them to "trustedDependencies" in package.json to allow them to run.
```

Many packages work without their script. If one does not, trust it.

## Trust a package

Add its name to `package.json` and run `bnpm install` again:

```json
{
  "trustedDependencies": ["esbuild"]
}
```

pnpm's `pnpm.onlyBuiltDependencies` works too.

A trusted package that ships a `binding.gyp` but no `install` or `preinstall` script is built
with `node-gyp rebuild`, as npm does (unless its package.json sets `"gypfile": false`). bnpm
uses the node-gyp that comes with npm, so npm must be installed for these packages.

## Turn off all scripts

```sh
bnpm install --ignore-scripts
```

This also skips your own project's install scripts, such as `prepare`.

## Wait before using new releases

Harmful releases are often found within hours or days. You can tell bnpm to skip versions that are too new. The value is in minutes, so this waits one day:

```sh
bnpm install --minimum-release-age 1440
```

To set it for a project, use `minimumReleaseAge: 1440` in `pnpm-workspace.yaml`.
