# Troubleshooting

## Cannot find module, but the package is installed

Your code, or a dependency, is importing a package it does not list. npm's flat folder hides this problem. Find out where the package comes from:

```console
$ bnpm why ms
express@5.3.0 > debug@4.4.3 > ms@2.1.3
```

If your own code imports it, add it with `bnpm add`. If a dependency is at fault, use the [hoisted layout](/guide/layouts#hoisted).

## A package is missing its binary or native module

Its install script was probably skipped. Look for `Ignored build scripts` in the install output, then [trust the package](/guide/install-scripts#trust-a-package).

## bnpm-lock.json is missing or out of date

`bnpm ci` and `--frozen-lockfile` stop when the lockfile does not match `package.json`. Run `bnpm install` on your machine and commit the new `bnpm-lock.json`.

## A build fails with the global store

The bundler may refuse files outside the project. Install without it:

```sh
bnpm install --no-global-store
```

On bnpm 0.3.3 and earlier, run `rm -rf node_modules` first, or the switch has no effect.

## "GLIBC_2.38 not found" on Linux

Your distribution is older than the prebuilt binary supports. Use Ubuntu 24.04, Debian 13 or Fedora 39 or newer, or [build from source](https://github.com/kumarrishav/bnpm#build-from-source).

## A registry "uses plain http"

bnpm allows plain HTTP only to your own machine. To trust another host, add it to `.npmrc`:

```ini
bnpm-allow-http=npm.corp.internal
```

## A new version does not show up

Registry data is cached for 5 minutes. Clear it with `bnpm cache clean`.

## Report a bug

Open an [issue](https://github.com/kumarrishav/bnpm/issues) with your `package.json`, your platform, and the output of `bnpm install -v`. Remove any tokens or private URLs first. Report security problems [privately](/security#reporting).
