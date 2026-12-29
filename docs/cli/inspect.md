# list, why, outdated, audit

## bnpm list

Lists your direct dependencies. Add `--depth` to go deeper. Short form: `ls`.

```console
$ bnpm list
esbuild 0.28.2 (dev)
express 5.3.0
zod 3.25.76
```

```sh
bnpm list --depth 1
```

## bnpm why

Shows every path that leads to a package.

```console
$ bnpm why ms
express@5.3.0 > debug@4.4.3 > ms@2.1.3
express@5.3.0 > send@1.2.1 > ms@2.1.3
```

## bnpm outdated

Lists direct dependencies that have a newer version. **Wanted** is the newest version your range allows.

```console
$ bnpm outdated
zod  current 3.25.76  wanted 3.25.76  latest 4.6.7
```

It exits with code 1 when something is outdated.

## bnpm audit

Checks installed versions against the registry's list of known vulnerabilities.

```sh
bnpm audit
bnpm audit --json
bnpm audit --audit-level high     # low, moderate, high or critical
```

It exits with code 1 when it finds a problem at or above the level you set.

## bnpm root, bnpm bin

Print the path of `node_modules` and `node_modules/.bin`.
