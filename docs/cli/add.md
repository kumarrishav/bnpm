# add, remove, update

## bnpm add

Adds a package to `package.json` and installs it.

```sh
bnpm add react                # latest version, saved as ^x.y.z
bnpm add react@18             # a range or tag
bnpm add -D typescript        # to devDependencies
bnpm add react react-dom      # several at once
```

You can also add packages from other places:

```sh
bnpm add my-lib@github:owner/repo#v1.0.0
bnpm add my-lib@file:../my-lib
```

In a workspace, choose members with `--filter`, or run the command in a member's folder. bnpm edits that member's `package.json` and keeps one lockfile at the root:

```sh
bnpm --filter web add zod
bnpm --filter web remove zod
```

See [add a dependency to a member](/guide/workspaces#add-a-dependency-to-a-member).

## bnpm remove

Removes packages from `package.json` and `node_modules`. Short forms: `rm`, `un`, `uninstall`.

```sh
bnpm remove lodash
```

## bnpm update

Moves packages to the newest version their range allows. Short forms: `up`, `upgrade`.

```sh
bnpm update                   # everything, within the ranges
bnpm update react             # one package
bnpm update --latest          # move to the latest version and rewrite the ranges
```

`--latest` can cross major versions. Check what would change with [`bnpm outdated`](/cli/inspect#bnpm-outdated).
