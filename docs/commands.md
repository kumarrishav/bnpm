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
| Show a package's details | `bnpm view <pkg>[@v] [field]` (`info`, `show`) | `pnpm view` | `bun pm view` | `npm view` |
| Search the registry | `bnpm search <words>` | `pnpm search` | — | `npm search` |
| Log in, out, who am I | `bnpm login` (`--auth-type legacy`), `bnpm logout`, `bnpm whoami` | `pnpm login` | — | `npm login` |
| Move a dist-tag | `bnpm dist-tag ls\|add\|rm` | `pnpm dist-tag` | — | `npm dist-tag` |
| Deprecate versions | `bnpm deprecate <pkg>[@range] "<msg>"` | `pnpm deprecate` | — | `npm deprecate` |
| Package owners | `bnpm owner ls\|add\|rm` | `pnpm owner` | — | `npm owner` |
| Unpublish | `bnpm unpublish <pkg>@<v>` (`<pkg> --force`) | `pnpm unpublish` | — | `npm unpublish` |
| Publish (experimental) | `bnpm publish [--tag t] [--access a] [--dry-run]` | `pnpm publish` | `bun publish` | `npm publish` |
| Allow / deny dependency builds | `bnpm approve-builds <pkg>... [!pkg] [--all]` | `pnpm approve-builds` | `bun pm trust` | `npm approve-scripts` |
| Patch a dependency | `bnpm patch <pkg>` then `bnpm patch-commit <dir>` | `pnpm patch` | `bun patch` | (patch-package) |
| Link a local package | `bnpm link [<dir>\|<name>]` | `pnpm link` | `bun link` | `npm link` |
| Import another tool's lockfile | `bnpm import` (also automatic on the first install) | `pnpm import` | (automatic) | — |
| Install a command globally | `bnpm add -g <pkg>` (also `install -g`), `remove -g`, `update -g`, `list -g` | `pnpm add -g` | `bun add -g` | `npm install -g` |
| Put global commands on PATH | `bnpm setup` | `pnpm setup` | — | — |
| Create package.json | `bnpm init` | `pnpm init` | `bun init` | `npm init` |
| Start a project from a template | `bnpm create <x>` / `bnpm init <x>` | `pnpm create` | `bun create` | `npm init <x>` |
| Bump the version, commit and tag | `bnpm version <major\|minor\|patch\|...>` | `pnpm version` | `bun pm version` | `npm version` |
| Read or edit package.json fields | `bnpm pkg get\|set\|delete` | `pnpm pkg` | `bun pm pkg` | `npm pkg` |
| Read or edit .npmrc | `bnpm config get\|set\|delete\|list` | `pnpm config` | — | `npm config` |
| Remove a link made by `link` | `bnpm unlink [<name>]` | `pnpm unlink` | `bun unlink` | `npm unlink` |
| node_modules / bin path | `bnpm root`, `bnpm bin` | `pnpm root`, `pnpm bin` | `bun pm bin` | `npm root` |
| Remove packages the lockfile does not list | `bnpm prune [--prod]` | `pnpm prune` | — | `npm prune [--omit dev]` |
| Run install scripts again | `bnpm rebuild [pkg]...` (`rb`) | `pnpm rebuild` | — | `npm rebuild` |
| Drop duplicate versions | `bnpm dedupe [--check]` | `pnpm dedupe [--check]` | — | `npm dedupe` |
| Store / cache maintenance | `bnpm store path\|prune`, `bnpm cache clean` | `pnpm store` | `bun pm cache` | `npm cache` |

## Install flags

| Flag | Meaning |
|---|---|
| `--frozen-lockfile` | Fail instead of changing `bnpm-lock.json` (what `bnpm ci` does) |
| `--prod` | Skip devDependencies |
| `--prefer-offline` | Use cached metadata even when it is older than 5 minutes |
| `--offline` | Never use the network: install only from the metadata cache and the store, and fail on anything missing |
| `--ignore-scripts` | Run no lifecycle scripts at all |
| `--no-optional` | Skip optionalDependencies |
| `--global-store` | Symlink into the shared global virtual store (fastest warm installs; opt-in) |
| `--no-global-store` | Force the project-local layout (the default) |
| `--linker hoisted` | Flat, npm-style `node_modules` (also `node-linker=hoisted` in `.npmrc`) |
| `--minimum-release-age <minutes>` | Never pick a version published more recently than this |
| `-v` | Print timings and a resolution timeline |
| `--silent` | Print nothing on success (also `--loglevel silent`, `--reporter silent`) |
| `--omit dev`, `--omit optional` | npm's spelling of `--prod` and `--no-optional` |
| `--registry <url>` | Use this registry for this command (beats `.npmrc` and `BNPM_REGISTRY`) |
| `-C <dir>`, `--dir <dir>`, `--prefix <dir>` | Run as if started in `<dir>` |
| `--no-frozen-lockfile`, `--prefer-frozen-lockfile` | Accepted for pnpm scripts; bnpm already updates the lockfile only when `package.json` changed |
| `--lockfile-only` | Resolve and write `bnpm-lock.json` without touching `node_modules` (npm: `--package-lock-only`). Packages are still downloaded into the store, so a later install needs no network |
| `--ignore-workspace` | Install the current folder as a project of its own, with its own lockfile, even inside a workspace |
| `--force`, `-f` | Remove `node_modules` and install it again from the lockfile (approved builds run again) |
| `--legacy-peer-deps`, `--strict-peer-deps`, `--shamefully-hoist`, `--no-package-lock` | The `.npmrc` setting of the same name, for this command |
| `--include dev\|optional\|peer` | Undo an `--omit` (npm), also `--production=false` |
| `--engine-strict`, `--ignore-engines` | Fail on, or skip, an `engines.node` that the `node` on PATH does not satisfy |
| `--prefer-online` | Check every cached package document with the registry before using it |
| `--resolution-only`, `--pure-lockfile` | pnpm's `--lockfile-only`; Yarn's "read the lockfile, never write it" |
| `--network-concurrency <n>` | Use at most `n` connections to the registry (default 64) |

Every flag that takes a value also accepts `--flag=value`.

## Add flags

| Flag | Meaning |
|---|---|
| `-D`, `--save-dev` | Add to `devDependencies` |
| `-O`, `--save-optional` | Add to `optionalDependencies` |
| `--save-peer` | Add to `peerDependencies` and `devDependencies` (as pnpm does) |
| `-E`, `--save-exact` | Save the exact resolved version (`1.2.3`) |
| `--save-prefix <p>` | Save the resolved version with this prefix, such as `~` (default `^`) |
| `-w`, `--workspace-root` | From inside a member, edit the workspace root's `package.json` |
| `--no-save` | Install the package without adding it to `package.json` or `bnpm-lock.json` (npm); the next install removes it |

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

`--include-workspace-root` also runs the command in the root, first. npm's `--workspace <name>`
selects a member like `--filter <name>`.
