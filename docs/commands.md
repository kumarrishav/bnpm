# Commands

Each bnpm command next to its pnpm, Bun and npm equivalent.

| Task | bnpm | pnpm | Bun | npm |
|---|---|---|---|---|
| Install everything | `bnpm install` (`i`) | `pnpm install` | `bun install` | `npm install` |
| CI install, lockfile must match | `bnpm ci` / `--frozen-lockfile` | `pnpm install --frozen-lockfile` | `bun ci` | `npm ci` |
| Add a dependency | `bnpm add <pkg>[@range] [-D]` | `pnpm add` | `bun add` | `npm install <pkg>` |
| Remove a dependency | `bnpm remove` (`rm`) | `pnpm remove` | `bun remove` | `npm uninstall` |
| Update within ranges / to latest | `bnpm update` (`up`) `[--latest]` | `pnpm update` | `bun update` | `npm update` |
| Show outdated dependencies | `bnpm outdated` | `pnpm outdated` | `bun outdated` | `npm outdated` |
| Why is a package installed | `bnpm why <pkg>` | `pnpm why` | `bun why` | `npm explain` |
| List installed packages | `bnpm list` (`ls`) `[--depth N]` | `pnpm list` | `bun pm ls` | `npm ls` |
| Run a script | `bnpm run <script>` or `bnpm <script>` | `pnpm run` | `bun run` | `npm run` |
| Run a local binary | `bnpm exec <cmd>` | `pnpm exec` | `bunx` | `npx` |
| Run a package without adding it | `bnpm dlx <pkg>` (`x`, or `bnpx <pkg>`) | `pnpm dlx` | `bunx` | `npx` |
| Every / selected workspace member | `bnpm -r <cmd>`, `bnpm --filter <sel> <cmd>` | `pnpm -r`, `--filter` | `bun --filter` | `npm -ws` |
| Security audit | `bnpm audit [--json] [--audit-level L]` | `pnpm audit` | `bun audit` | `npm audit` |
| Build the package tarball | `bnpm pack [--dry-run]` | `pnpm pack` | `bun pm pack` | `npm pack` |
| Publish | `bnpm publish [--tag t] [--access a] [--dry-run]` | `pnpm publish` | `bun publish` | `npm publish` |
| Patch a dependency | `bnpm patch <pkg>` then `bnpm patch-commit <dir>` | `pnpm patch` | `bun patch` | (patch-package) |
| Link a local package | `bnpm link [<dir>\|<name>]` | `pnpm link` | `bun link` | `npm link` |
| Create package.json | `bnpm init` | `pnpm init` | `bun init` | `npm init` |
| node_modules / bin path | `bnpm root`, `bnpm bin` | `pnpm root`, `pnpm bin` | `bun pm bin` | `npm root` |
| Store / cache maintenance | `bnpm store path\|prune`, `bnpm cache clean` | `pnpm store` | `bun pm cache` | `npm cache` |

## Install flags

| Flag | Meaning |
|---|---|
| `--frozen-lockfile` | Fail instead of changing `bnpm-lock.json` (what `bnpm ci` does) |
| `--prod` | Skip devDependencies |
| `--prefer-offline` | Use cached metadata even when it is older than 5 minutes |
| `--ignore-scripts` | Run no lifecycle scripts at all |
| `--no-optional` | Skip optionalDependencies |
| `--global-store` | Symlink into the shared global virtual store (fastest warm installs; opt-in) |
| `--no-global-store` | Force the project-local layout (the default) |
| `--linker hoisted` | Flat, npm-style `node_modules` (also `node-linker=hoisted` in `.npmrc`) |
| `--minimum-release-age <minutes>` | Never pick a version published more recently than this |
| `-v` | Print timings and a resolution timeline |
| `--silent` | Print nothing on success |

## Workspace selectors

`--filter` accepts the same selectors as pnpm:

- `name` or `@scope/*`: members by package name (`*` is a wildcard)
- `./packages/*`: members by path
- `name...`: a member and everything it depends on in the workspace
- `...name`: a member and everything in the workspace that depends on it
- `!selector`: exclude

Commands run in dependency order. Members without the requested script are skipped.
Members that do not depend on each other run at the same time, up to 4 at once
(`--workspace-concurrency <n>`; `1` runs them one by one), and each output line is prefixed
with the member's name. `--parallel` starts every selected member at once and ignores
dependency order, for `dev` and `watch` scripts. The first failure stops the run.
