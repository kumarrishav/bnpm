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

In a workspace, use `-r` for every member or `--filter` for some:

```sh
bnpm -r run test
bnpm --filter "@acme/*" build
```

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
