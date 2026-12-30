# Workspaces

A workspace is one repository that holds several packages. bnpm installs them together with one `bnpm-lock.json` at the root.

## Set up

List the members in the root `package.json`:

```json
{
  "name": "acme",
  "private": true,
  "workspaces": ["packages/*", "apps/*"]
}
```

Or in `pnpm-workspace.yaml`:

```yaml
packages:
  - "packages/*"
  - "apps/*"
```

Members depend on each other with the `workspace:` protocol:

```json
{
  "name": "@acme/ui",
  "dependencies": { "@acme/utils": "workspace:*" }
}
```

Run `bnpm install` at the root to install every member. A member's `bin` commands are linked into the `node_modules/.bin` of every member that depends on it, so `bnpm exec` and scripts can run them.

## Run scripts across members

`-r` runs a command in every member, dependencies first. Members without the script are skipped. Members that do not depend on each other run at the same time (4 at once by default; `--workspace-concurrency <n>` changes it, and `--parallel` starts all of them at once for `dev` scripts).

```console
$ bnpm -r run build

> @acme/utils (packages/utils): build
> @acme/ui (packages/ui): build
> web (apps/web): build
```

## Select members

| Selector | Members it picks |
|---|---|
| `--filter web` | The member named `web` |
| `--filter "@acme/*"` | Every member whose name matches |
| `--filter "./packages/*"` | Every member in that folder |
| `--filter "web..."` | `web` and everything it depends on |
| `--filter "...@acme/utils"` | `@acme/utils` and everything that depends on it |
| `--filter "!web"` | Everything except `web` |

Quote selectors that contain `*` or `!`, so your shell leaves them alone.

## Add a dependency to a member

Select the member with `--filter`, from anywhere in the workspace:

```sh
bnpm --filter web add zod
bnpm --filter web remove zod
bnpm --filter "./apps/*" update
```

Or run the command in the member's folder:

```sh
cd apps/web
bnpm add zod
```

Either way bnpm edits the member's `package.json` and installs from the root, so the workspace keeps one `bnpm-lock.json`. `-r` selects every member. A filter that matches no member is an error and changes nothing.

`update` in a member without package names updates that member's dependencies only.

::: warning bnpm 0.3.3 and earlier
`--filter` was ignored by `add` and `remove`, which changed the root `package.json`, and `bnpm add` in a member's folder created a second `bnpm-lock.json` there. Edit the member's `package.json` and run `bnpm install` at the root on those versions.
:::

## Members with different peer versions

When members use different versions of a peer dependency, such as React 17 in one member and
React 18 in another, a package that needs that peer gets one copy per version, as pnpm does.
Each member then loads only its own React. The copies show up in `bnpm-lock.json` with the peer
in the key:

```json
"use-sync-external-store@1.2.0(react@17.0.2)": { ... },
"use-sync-external-store@1.2.0(react@18.3.1)": { ... }
```

Peers come from each member's own dependencies. A package with only one set of peers keeps its
plain `name@version` key, so a project without conflicting peers gets the same lockfile as
before. bnpm 0.3.4 and earlier cannot read a lockfile with these copies.

## Install a member as a copy (injected)

A member that depends on another with `workspace:` gets a symlink to its folder. When the shared
member has a peer dependency, such as React, it then sees its own React rather than the app's.
Mark it injected, as in pnpm:

```json
{
  "dependencies": { "react": "17.0.2", "ui": "workspace:*" },
  "dependenciesMeta": { "ui": { "injected": true } }
}
```

bnpm then installs `ui` as a packed copy (the files `bnpm pack` would include) with its peers
coming from this app, so two apps on React 17 and 18 each get their own copy. Workspace members
`ui` depends on are injected the same way. The copy is packed again on every install, so edits
show up after `bnpm install`.

## Catalogs

A catalog keeps a version in one place for every member. In `pnpm-workspace.yaml`:

```yaml
packages:
  - "packages/*"
catalog:
  react: ^19.0.0
```

Members then refer to it:

```json
{ "dependencies": { "react": "catalog:" } }
```

Catalogs also work in the root `package.json`, under `workspaces.catalog` and `workspaces.catalogs`.
