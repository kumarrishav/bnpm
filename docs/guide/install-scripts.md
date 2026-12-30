# Install scripts

Some packages run a script when they are installed, usually to compile code or download a binary. These scripts can run anything on your machine, so bnpm skips them unless you trust the package.

When it skips one, it tells you:

```console
$ bnpm add -D esbuild
Ignored build scripts: esbuild.
  Run `bnpm approve-builds esbuild` to allow them (or `bnpm approve-builds !<name>` to deny one).
```

Many packages work without their script. If one does not, approve it.

## Approve or deny a package

```sh
bnpm approve-builds esbuild sharp   # allow these, and build them now
bnpm approve-builds '!core-js'      # deny one (quote the ! in your shell)
bnpm approve-builds --all           # allow everything the last install skipped
bnpm approve-builds                 # list what the last install skipped
```

The decisions go to pnpm's `allowBuilds` in `pnpm-workspace.yaml` when the project has one,
and to npm's `allowScripts` in `package.json` otherwise:

```yaml
# pnpm-workspace.yaml
allowBuilds:
  esbuild: true
  core-js: false
  nx@21.6.4 || 21.6.5: true
```

```json
{
  "allowScripts": { "esbuild": true, "core-js": false }
}
```

bnpm reads every format other package managers use, together, so a project keeps working
whichever one it was set up with:

| Setting | Where | Notes |
| --- | --- | --- |
| `allowBuilds` | pnpm-workspace.yaml (pnpm 11+) | `true` allows, `false` denies |
| `allowScripts` | package.json (npm 12+) | `true` allows, `false` denies |
| `trustedDependencies` | package.json (Bun) | a list of names |
| `onlyBuiltDependencies` / `neverBuiltDependencies` | pnpm-workspace.yaml, or `pnpm` in package.json (pnpm 10 and earlier) | lists of names to allow / deny |

A key can be a name (`esbuild`), a name with versions (`nx@21.6.4 || 21.6.5`, or a range), or a
git or tarball URL (`foo@git+https://github.com/org/foo.git`, optionally with `#<commit>`). A
denial always wins over an approval. As in npm and pnpm, a name alone in `allowBuilds` or
`allowScripts` approves only packages from the registry, not a git or tarball dependency of
that name. Names in `trustedDependencies` and `onlyBuiltDependencies` approve any source, as
they always have.

Editing these settings by hand works too: the next `bnpm install` notices the change and
builds what is newly approved.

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
