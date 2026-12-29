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

Run `bnpm install` at the root to install every member.

## Run scripts across members

`-r` runs a command in every member, dependencies first. Members without the script are skipped.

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

Edit the member's `package.json`, then install from the root:

```sh
bnpm install
```

::: warning Don't use `--filter` with `add` or `remove`
In bnpm 0.3.3, `bnpm --filter web add zod` ignores the filter and changes the root `package.json`. Running `bnpm add` inside a member's folder updates the right file, but also creates a second `bnpm-lock.json` there.
:::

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
