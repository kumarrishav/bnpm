# run, exec, dlx

## bnpm run

Runs a script from `package.json`. `pre` and `post` scripts run around it.

```sh
bnpm run build
bnpm build            # the same, when no bnpm command has that name
bnpm run              # list the scripts
```

Everything after the script name goes to the script. You don't need `--`; if you write it right after the script name, bnpm drops it, as npm does (`bnpm run test -- --watch` passes `--watch`). `bnpm exec -- <cmd>` drops a leading `--` too.

```sh
bnpm run test --watch
```

`--if-present` (anywhere before `--`) exits quietly when the script does not exist, as in npm.

In a workspace, use `-r` for every member or `--filter` for some:

```sh
bnpm -r run test
bnpm --filter "@acme/*" build
```

## Where it runs

Run bnpm from anywhere inside a project: it uses the nearest `package.json` at or above the current folder, as npm, pnpm and Bun do. Scripts run in the project's folder.

## Script environment

Scripts get the variables npm sets, so tools written for npm work unchanged:

| Variable | Value |
|---|---|
| `npm_lifecycle_event`, `npm_lifecycle_script` | The script's name and its command |
| `npm_package_name`, `npm_package_version`, `npm_package_json` | From the project's `package.json` |
| `npm_package_config_<key>` | Each string or number in the `config` field |
| `npm_execpath` | The path of the bnpm binary |
| `npm_node_execpath`, `NODE` | The first `node` on `PATH` |
| `npm_config_user_agent` | `bnpm/<version> npm/? node/? <os> <cpu> workspaces/false` |
| `npm_command` | `run-script`, or `install` for install scripts |
| `INIT_CWD` | The folder you ran bnpm in |

`node_modules/.bin` comes first on `PATH`. Settings from `.npmrc` are not exported as `npm_config_*`.

## bnpm exec

Runs a binary from `node_modules/.bin`.

```sh
bnpm exec tsc --noEmit
```

## bnpm dlx

Runs a package without adding it to your project, like `npx`. Short forms: `bnpm x`, and `bnpx`, which the installer adds next to `bnpm`.

```sh
bnpm dlx cowsay hi
bnpm dlx create-vite@latest my-app
bnpx cowsay hi
```

The package is kept in the store, so the next run starts faster.
