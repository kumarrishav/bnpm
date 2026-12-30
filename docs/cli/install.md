# install, ci

## bnpm install

Installs everything in `package.json`. Short form: `bnpm i`.

```sh
bnpm install
```

It writes `bnpm-lock.json` when the lockfile is missing or out of date. If nothing has changed, it exits straight away:

```console
$ bnpm install
Already up to date (0ms)
```

## bnpm ci

Installs exactly what is in `bnpm-lock.json`, and fails if it does not match `package.json`. It is the same as `bnpm install --frozen-lockfile`.

```sh
bnpm ci
```

Unlike `npm ci`, it does not delete `node_modules` first.

## Options

| Flag | Effect |
|---|---|
| `--frozen-lockfile` | Fail instead of changing the lockfile |
| `--prod`, `-P` | Skip `devDependencies` |
| `--no-optional` | Skip `optionalDependencies` |
| `--ignore-scripts` | Run no install scripts, including your project's own |
| `--prefer-offline` | Use cached registry data even when it is more than 5 minutes old |
| `--offline` | Never use the network: install only from the metadata cache and the store, and fail on anything missing |
| `--global-store` | Use the shared [global store](/guide/layouts#global-store) |
| `--no-global-store` | Use the isolated layout, even if `.npmrc` turns the global store on |
| `--linker hoisted` | Use a flat, npm-style [layout](/guide/layouts#hoisted) |
| `--minimum-release-age <minutes>` | Skip versions published more recently than this |
| `-v`, `--verbose` | Print timings |
| `-s`, `--silent` | Print nothing on success |
| `--omit dev`, `--omit optional` | npm's spelling of `--prod` and `--no-optional` |
| `--registry <url>` | Use this registry for this install |

`bnpm add` takes `-D`, `-O`, `--save-peer`, `-E`/`--save-exact`, `--save-prefix <p>` and `-w`.
See [commands](/commands#add-flags).
