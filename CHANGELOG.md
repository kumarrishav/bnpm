# Changelog

All notable changes to bnpm. Versions follow [semver](https://semver.org); before 1.0.0,
a minor or patch release may contain breaking changes, which are listed under **Breaking**.

## Unreleased

## 0.5.0 — 2027-01-02

New commands for switching from npm and pnpm without changing scripts: `prune`, `rebuild`,
`dedupe`, `version`, `pkg`, `config`, `create`, `unlink`, the registry and account commands,
and many npm, pnpm and Yarn flags. Four bugs of 0.4.x are fixed, among them a crash of
`audit` and `publish` on macOS and `ci --prod` refusing a normal lockfile.

### Added

- `bnpm prune` removes everything in `node_modules` that `bnpm-lock.json` does not list, and
  with `--prod` (`--omit dev`) the devDependencies too, as `npm prune` does. It installs
  nothing new and never changes the lockfile; with a lockfile that is out of date with
  package.json it fails and says to run `bnpm install` (#53).
- `bnpm rebuild [pkg]...` (`rb`) runs the approved install scripts of the installed packages
  (or only those named) again, for example after switching Node.js versions. Packages
  without approval stay unbuilt, and the project's own install scripts do not run, as with
  `npm rebuild` (#53).
- `bnpm dedupe` resolves again, giving every range the highest version the lockfile already
  has, so copies no range needs any more are removed; it never picks a version newer than the
  lockfile's. `--check` reports what would change and exits 1 without writing anything, for
  CI (#53).
- `bnpm version <major|minor|patch|premajor|preminor|prepatch|prerelease|x.y.z>` writes the
  new version to package.json and, in a git work tree, commits package.json (and
  bnpm-lock.json) and tags `v<version>`, running `preversion`, `version` and `postversion`, as
  `npm version` does. Uncommitted changes to tracked files are refused. `--preid`,
  `-m/--message` (`%s` is the version), `--no-git-tag-version` (also `git-tag-version=false`
  in .npmrc) and `--allow-same-version` work as in npm (#55).
- `bnpm pkg get|set|delete` reads and edits package.json fields by path (`scripts.build`),
  keeping the file's formatting; `pkg set --json` takes JSON values (#55).
- `bnpm config get|set|delete|list` reads and edits .npmrc: the user's `~/.npmrc` by default,
  as npm writes, or the project's with `--location project`. Tokens and passwords are shown
  as `(protected)`, and a file holding one is kept readable by its owner only (#55).
- `bnpm create <x>` and `bnpm init <x>` run the `create-<x>` package (`@scope/x` runs
  `@scope/create-x`), as npm, pnpm and Bun do; `bnpm init -y` is accepted (#55).
- `bnpm unlink <name>` removes a link `bnpm link <name>` made and installs again, so the
  registry version returns; `bnpm unlink` in a linked package unregisters it (#55).
- Aliases: `t` / `tst` (run the test script), `explain` (why), `rb` (rebuild), `ddp`
  (dedupe); `bnpm help <command>` shows one command's help (#55).
- More npm, pnpm and Yarn flags (#51):
  - `--force` (`-f`) reinstalls: `node_modules` is removed and built again from the lockfile,
    and approved install scripts run again;
  - `--legacy-peer-deps`, `--strict-peer-deps`, `--shamefully-hoist` and `--no-package-lock`
    (Yarn: `--no-lockfile`) work like the .npmrc settings of the same name, for one command;
  - `--include dev|optional|peer` (wins over `--omit`), `--production=false`,
    `--frozen-lockfile=false`, `--engine-strict`, `--ignore-engines`, `--prefer-online`
    (check every cached package document with the registry), `--resolution-only` (pnpm's
    `--lockfile-only`), `--pure-lockfile` (Yarn: read the lockfile, never write it),
    `-q`/`--quiet`, and `run --silent <script>`;
  - accepted with nothing to change: `--no-fund`, `--no-audit`, `--no-progress`, `--color`,
    `--no-color`, `--foreground-scripts`, `--yes`, `--non-interactive`, `--save`, `-S`,
    `--install-links` (bnpm already installs `file:` folders that way).
- Registry and account commands (#54): `bnpm view <pkg>[@version|@range|@tag] [field...]`
  (also `info`, `show`; `--json`), `search`, `whoami`, `login` (npm's web login, or
  `--auth-type legacy` with a user name and password; the token goes to `~/.npmrc`, readable
  by its owner only), `logout` (revokes the token and removes it), `dist-tag ls|add|rm`,
  `deprecate <pkg>[@range] "<message>"` (`""` lifts it), `owner ls|add|rm` and
  `unpublish <pkg>@<version>` (the whole package only with `--force`). Writes take `--otp`.
  `tests/registry.sh` checks them against a local Verdaccio; npm's web login and
  `owner add/rm` follow the npm client's requests but are not tested, as Verdaccio has
  neither.

### Fixed

- `bnpm ci --prod` (and `--frozen-lockfile --prod`) refused a lockfile that lists
  devDependencies, which is every lockfile a normal install writes. `--prod` now installs
  from the full lockfile and leaves out only what devDependencies alone need.
- `bnpm install --prod` rewrote `bnpm-lock.json` without the devDependencies, so the next
  full install resolved them again. The lockfile now always describes devDependencies too,
  as npm's does; `--prod` only changes what is put in `node_modules`. A lockfile an earlier
  `install --prod` wrote still works with `ci --prod`, and a plain install completes it.
- macOS: `bnpm audit` and `bnpm publish` crashed (segmentation fault) since 0.4.0, which
  loads libcurl only when the network is needed: their requests did not load it. Every request
  now loads it first.
- With `lockfile=false` / `package-lock=false` in .npmrc, an install with `node_modules`
  already in place still wrote `bnpm-lock.json` (from the copy `node_modules` keeps).

## 0.4.4 — 2027-01-02

### Fixed

- Installs in a large workspace were slow since 0.4.0: linking each `workspace:`, `file:` or
  `link:` dependency searched the whole workspace again for its members (`packages/**/*` walks
  every folder). The members are now found once per install. On Babylon.js (86 members) a
  frozen install from a warm store takes 0.37 s instead of 9.5 s; the links are unchanged.

## 0.4.3 — 2027-01-02

### Changed

- Built with Blood 0.0.30 (compiler correctness fixes and faster generated code). The binary is
  about 5% smaller; a 0.0.27 and a 0.0.30 build resolve and install identically.

### Fixed

- The same lockfile could give different `node_modules`. A fresh install, `bnpm ci` and a
  reinstall now link exactly the same files (checked on all seven projects of vlt's benchmark
  suite, in both layouts). Three causes:
  - the hidden fallback folder `node_modules/.bnpm/node_modules` took the first copy of each
    name in the graph's internal order, which differs between a fresh install and a lockfile
    install (on a Next.js app, `resolve` 2.0.0-next.7 after install, 1.22.14 after `ci`). The
    copy nearest the project now wins, whatever the order;
  - a workspace member's dependency with peer variants was matched to the lockfile by name and
    range, so it could get another member's variant. Members now get the exact entry the
    lockfile recorded for them;
  - peer variants were worked out again from the lockfile, which was not stable on real
    workspaces (`ci` on Babylon.js linked 176 files differently). A lockfile that matches is now
    installed exactly as written, which also saves 1-4 ms on every warm install.
- A reinstall no longer rewrites an up-to-date workspace lockfile. A peer variant reached only
  through an optional peer is marked optional when first written (it was marked at the next
  install instead); a lockfile written by 0.4.x gains that mark once.
- A workspace with links between its members reinstalled everything on every `bnpm install`,
  even with nothing changed (since 0.4.0): on Babylon.js a no-op took 2-7 s instead of about
  20 ms. The check that the member links are still in place compared the link text with an
  absolute path, but member links are relative since 0.4.0. It now resolves them first, and a
  removed or changed link is still noticed and restored.
- Two bnpm processes installing at the same time into one store (two terminals, parallel CI
  jobs on one machine) failed about 6 times in 10 when both unpacked the same new package:
  they shared a temporary folder and removed each other's files ("write into …/tmp/… failed").
  Each process now unpacks into its own folder and the first to finish publishes it (0.3 and
  0.4 both had this).
- `bnpm ci` and `--frozen-lockfile` rejected a workspace lockfile written by bnpm 0.3 as out of
  date when a member has peer dependencies it does not list itself: 0.4.0 to 0.4.2 recorded
  those members' peers twice. Each input is recorded once again, as in 0.3, and neither order
  nor repetition matters when comparing, so lockfiles from 0.3 and 0.4 are both accepted.

## 0.4.2 — 2027-01-01

### Fixed

- A large install could fail with "write into …/tmp/… failed (errno 2)" (vlt's Babylon.js
  benchmark, about one run in three, new in 0.4.0). Two peer variants of one package share a
  tarball, and both were downloaded and unpacked into the same temporary folder at once. Each
  tarball is now downloaded and unpacked once.
- A package that something below it peers on (webpack and its plugins, `@babel/core`) got a
  needless extra copy keyed by itself, such as `webpack@5.114.5(webpack@5.114.5)`. A package
  now satisfies its own name, as in pnpm. Lockfiles with such keys still install; they lose the
  extra copy at the next resolution.

## 0.4.1 — 2027-01-01

### Fixed

- bnpm 0.4.0 crashed writing `bnpm-lock.json` when a package's metadata held non-ASCII text (for
  example a peer range such as `≥1.0.0`), which stopped installs of larger projects. Lockfile,
  `package.json`, `.npmrc` and shell text is now copied without splitting multi-byte characters.
- Upgrading from 0.3 without changing anything no longer breaks a project:
  - a lockfile written before 0.4.0 for a project with its own `peerDependencies` is accepted by
    `bnpm ci` and `--frozen-lockfile` again (a plain `bnpm install` adds the peers to it);
  - `"packageManager": "bnpm@0.3.x"` is a warning, not an error;
  - a global `strict-ssl=false` and a token without a registry in `.npmrc` are ignored with a
    warning instead of refused (0.3 ignored them silently);
  - git and tarball-URL dependencies of dependencies are allowed again by default
    (`allow-git` / `allow-remote` default to `all`); set them to `root` for npm 12's stricter rule.

## 0.4.0 — 2026-12-31

### Fixed

- The hoisted layout (`--linker hoisted`, `node-linker=hoisted`) installed nothing for workspace
  members, yet reported success. Members' dependencies are now placed as npm places them: at
  the top level, or in the member's own `node_modules` when the root needs another version, with
  each member's commands in its `node_modules/.bin`
  ([#88](https://github.com/kumarrishav/bnpm/issues/88)).
- A `file:` folder dependency's own dependencies were not installed, so its code could not
  `require` them. The folder is now packed (as `bnpm pack` would) and installed like a
  registry package with its dependencies, as pnpm does; it is packed again on every install,
  and the lockfile records it by its path relative to the project
  ([#46](https://github.com/kumarrishav/bnpm/issues/46)).
- `bnpm pack` and `bnpm publish` copied `workspace:` and `catalog:` specs into the published
  package.json, so nobody could install the package. They are now resolved as pnpm does
  (`workspace:^` → `^1.2.3`, `catalog:` → the catalog's range), and a spec that cannot be
  resolved stops the publish ([#22](https://github.com/kumarrishav/bnpm/issues/22)).
- `bnpm pack` and `bnpm publish` now run lifecycle scripts in npm's order: `prepack`,
  `prepare`, `postpack`, and for publish also `prepublishOnly`, `publish` and `postpublish`
  (`--ignore-scripts` skips them). A missing token is reported before any script runs
  ([#23](https://github.com/kumarrishav/bnpm/issues/23)).
- `bnpm install <pkg>` (and `bnpm i -D <pkg>`) printed "Already up to date" and did nothing.
  It now adds the packages, as `bnpm add` does, like npm, pnpm and Bun. `bnpm ci <pkg>` is an
  error ([#21](https://github.com/kumarrishav/bnpm/issues/21)).
- The commands of workspace members and of `file:`/`link:` folders were not linked into
  `node_modules/.bin`, so `bnpm exec <cmd>` and scripts could not find them. They are now
  linked like registry packages' commands ([#25](https://github.com/kumarrishav/bnpm/issues/25)).
- The project's own `peerDependencies` were not installed. Required peers that the project does
  not also list as a dependency are now installed, as npm, pnpm and Bun do
  ([#26](https://github.com/kumarrishav/bnpm/issues/26)).

### Breaking

- `.npmrc` settings that would apply to every registry are refused with an error instead of
  being ignored: a global `strict-ssl=false` (use `//host/:strict-ssl=false`), and a token,
  `_auth`, `username` or `_password` without a registry prefix (as pnpm 13 does)
  ([#45](https://github.com/kumarrishav/bnpm/issues/45)).
- `file:` folder dependencies are copied into `node_modules` (packed, honouring the folder's
  `files` and `.npmignore`) instead of symlinked, so edits need another `bnpm install`. Use
  `link:` to keep a live symlink ([#46](https://github.com/kumarrishav/bnpm/issues/46)).
- A `bnpm-lock.json` with peer variants (above) cannot be read by bnpm 0.3.4 and earlier, which
  reject the `name@version(peer@version)` keys; it stays `"lockfileVersion": 1`. bnpm now refuses
  a lockfile version newer than it knows, with a clear message, for future format changes.
  Lockfiles also record each package's `peerDependencies` (a new field older versions ignore),
  so they change once on the next resolution. An existing workspace lockfile written before this gets its variants at the
  next resolution (for example after changing a dependency).
- Git and tarball-URL dependencies of dependencies are refused by default, as in npm 12: they
  are allowed only as the project's (or a workspace member's) own dependencies. The error
  names the package and what needs it. `allow-git=all` / `allow-remote=all` in `.npmrc`
  restores the old behaviour; `none` refuses them entirely
  ([#48](https://github.com/kumarrishav/bnpm/issues/48)).
- A project with its own required `peerDependencies` gets `peer` lines in `bnpm-lock.json`'s
  `specs`, so its lockfile must be refreshed once with `bnpm install` (`bnpm ci` reports it
  as out of date until then).
- `bnpm exec -- <cmd>` ran `--` as the command; a leading `--` is now dropped, as npm does.
  `bnpm run <script> -- <args>` also passes the arguments without the `--`
  ([#28](https://github.com/kumarrishav/bnpm/issues/28)).
- `bnpm version patch` printed bnpm's own version and exited 0. Bumping the package version is
  not implemented yet, so it now fails with a message instead
  ([#29](https://github.com/kumarrishav/bnpm/issues/29)).
- The migration guide still said `--filter <member> add` differs from pnpm
  ([#40](https://github.com/kumarrishav/bnpm/issues/40)).
- `--offline` no longer falls back to the network: an install uses only the metadata cache and
  the store and fails, naming the package, when something is missing. `--prefer-offline` keeps
  the old behaviour ([#37](https://github.com/kumarrishav/bnpm/issues/37)).
- `--dry-run` (pack, publish) and `--json` (audit) are refused by other commands instead of
  being silently ignored; `bnpm install --dry-run` used to install for real
  ([#27](https://github.com/kumarrishav/bnpm/issues/27)).
- bnpm now finds the project from any folder inside it, using the nearest `package.json` at
  or above the current folder, as npm, pnpm and Bun do
  ([#33](https://github.com/kumarrishav/bnpm/issues/33)).
- Scripts get the rest of npm's environment: `INIT_CWD`, `npm_lifecycle_script`,
  `npm_package_json`, `npm_package_config_*`, `npm_node_execpath` and `NODE`, and
  `npm_execpath` is now the bnpm binary's full path
  ([#34](https://github.com/kumarrishav/bnpm/issues/34)).
- Links in workspace members' `node_modules` (and to folders inside the project) were
  absolute, so moving or mounting the repository elsewhere broke them. They are now relative,
  like the root's ([#36](https://github.com/kumarrishav/bnpm/issues/36)).
- Network errors say what happened ("could not resolve the host name", "404 Not Found")
  instead of raw libcurl codes, and unsupported dependency specs say why (`#semver:` git
  ranges, Bitbucket, plain-http tarballs) ([#35](https://github.com/kumarrishav/bnpm/issues/35)).
- Commands run in a folder without a `package.json` now act on the nearest one above it
  (they used to fail with "no package.json"). `init`, `dlx`, `store` and `cache` are
  unchanged.
- With `engine-strict=true` in `.npmrc`, an install now fails when the `node` on `PATH` does not
  satisfy `engines.node` (bnpm used to ignore the setting).
- bnpm used to ignore these `.npmrc` settings. A project that already sets `ignore-scripts=true`
  now runs no install scripts, `package-lock=false` / `lockfile=false` now stop
  `bnpm-lock.json` from being written, and `save-exact` / `save-prefix` change what
  `bnpm add` writes.

### Added

- `dependenciesMeta.<name>.optional` (pnpm): a direct dependency that cannot be installed on this
  platform is skipped (and kept in the lockfile for other platforms) instead of installed with a
  warning; it stays in its own group, and an unresolvable version still fails. `dependenciesMeta`
  flags are now inputs of `bnpm-lock.json`, so a lockfile written by a project using `injected`
  is refreshed once ([#52](https://github.com/kumarrishav/bnpm/issues/52)).
- pnpm's `public-hoist-pattern` (with `!` exclusions) and `shamefully-hoist`, in `.npmrc` or
  as `publicHoistPattern` / `shamefullyHoist` in pnpm-workspace.yaml: matching packages are also
  linked into the root `node_modules` of the isolated layouts. Nothing is hoisted by default
  ([#52](https://github.com/kumarrishav/bnpm/issues/52)).
- Peer settings: `auto-install-peers=false` (also `autoInstallPeers` in pnpm-workspace.yaml and
  `--omit peer`) stops installing missing peers, npm's `legacy-peer-deps=true` also silences peer
  warnings, and `strict-peer-dependencies=true` (also `strictPeerDependencies`) makes unmet peers
  fail the install. Non-default settings are recorded in `bnpm-lock.json`'s specs, so changing
  one resolves again ([#52](https://github.com/kumarrishav/bnpm/issues/52)).
- `catalog:` and `catalog:<name>` as override values (`"overrides": {"react": "catalog:"}`) take
  the version from that catalog, as pnpm resolves them; a missing entry is an error
  ([#52](https://github.com/kumarrishav/bnpm/issues/52)).
- `dependenciesMeta.<name>.injected` (pnpm): a workspace member is installed as a packed copy
  instead of a symlink, with its peers from the importing project, so apps on different React
  versions each get their own copy; members it depends on are injected too
  ([#52](https://github.com/kumarrishav/bnpm/issues/52), decided in
  [#46](https://github.com/kumarrishav/bnpm/issues/46)).
- More npm/pnpm flags: `--lockfile-only` (also npm's `--package-lock-only`),
  `--ignore-workspace`, `--network-concurrency <n>`, and `add --no-save`
  ([#51](https://github.com/kumarrishav/bnpm/issues/51)).
- Corporate network settings in `.npmrc`: `proxy` / `https-proxy` / `noproxy`, `cafile` and
  `ca` (replacing the system CAs), basic auth per registry (`//host/:_auth`, or `username` +
  `_password`), and `//host/:strict-ssl=false` for one host. They apply to installs, `audit`,
  `info` and `publish` ([#45](https://github.com/kumarrishav/bnpm/issues/45)).
- Global installs: `bnpm add -g <pkg>` (also `install -g`), `remove -g`, `update -g`,
  `list -g`, `root -g` and `bin -g`. Each package gets a project of its own in
  `~/.bnpm/global/<name>` (as pnpm does), installed with the global store, and its commands are
  linked into `~/.bnpm/bin`; a command another package already provides is refused.
  `bnpm setup` adds `~/.bnpm/bin` to PATH in the shell's startup file. `BNPM_HOME` moves
  `~/.bnpm` ([#44](https://github.com/kumarrishav/bnpm/issues/44)).
- `bnpm approve-builds <pkg>...` approves dependencies' install scripts (`!pkg` denies,
  `--all` approves everything the last install skipped) and builds them right away. It writes
  pnpm's `allowBuilds` to pnpm-workspace.yaml when the project has one, npm's `allowScripts`
  to package.json otherwise ([#43](https://github.com/kumarrishav/bnpm/issues/43)).
- Build approvals are read from every format, together: pnpm's `allowBuilds` (pnpm 11+), npm
  12's `allowScripts`, Bun's `trustedDependencies`, and pnpm's `onlyBuiltDependencies` /
  `neverBuiltDependencies` (in pnpm-workspace.yaml or package.json). Keys can pin versions
  (`nx@21.6.4 || 21.6.5`) or name a git/tarball URL, and a denial wins. Projects that had moved
  to `allowBuilds` or `allowScripts` no longer have their builds silently skipped. Editing the
  approvals makes the next `bnpm install` build what is newly allowed.
- The first `bnpm install` of a project with no `bnpm-lock.json` keeps the versions recorded in
  its `package-lock.json` / `npm-shrinkwrap.json`, `pnpm-lock.yaml`, `bun.lock` or `yarn.lock`
  (Yarn 1 and 2+), so switching to bnpm upgrades nothing. Versions that no longer fit
  package.json are resolved again and named in a warning. `bnpm import` does the same on
  purpose; `bnpm ci` without a `bnpm-lock.json` points to it
  ([#42](https://github.com/kumarrishav/bnpm/issues/42)).
- Workspace members that use different versions of a peer dependency (React 17 in one member,
  18 in another) get one copy of each package that needs it per version, as pnpm does
  (`use-sync-external-store@1.2.0(react@17.0.2)`), so a member no longer loads another
  member's React ("Invalid hook call"). Peers come from each member's own dependencies;
  packages with one set of peers keep their plain key
  ([#41](https://github.com/kumarrishav/bnpm/issues/41)).
- package.json's package manager pins are checked on every install: `"packageManager":
  "bnpm@x"` stops an incompatible bnpm (`^x`), another package manager there is a warning, and
  npm's `devEngines.packageManager` / `devEngines.runtime` warn on a mismatch (an error with
  engine-strict or `"onFail": "error"`) ([#47](https://github.com/kumarrishav/bnpm/issues/47)).
- `package-import-method` (`.npmrc`) / `packageImportMethod` (pnpm-workspace.yaml): `auto`,
  `clone`, `clone-or-copy`, `hardlink` or `copy`, as in pnpm. On Linux, `copy` or
  `clone-or-copy` keep an edit in `node_modules` from changing the store (and every other
  project) through a hard link ([#49](https://github.com/kumarrishav/bnpm/issues/49)).
- Warnings when bnpm resolves: a peer dependency outside the requested range or missing, and
  deprecated versions (direct dependencies with npm's message, the rest summarized)
  ([#32](https://github.com/kumarrishav/bnpm/issues/32)).
- `engines.node` of the project and its workspace members is checked against the `node` on
  `PATH`: a warning, or an error with `engine-strict=true`
  ([#31](https://github.com/kumarrishav/bnpm/issues/31)).
- Settings in the project's `.npmrc` and `pnpm-workspace.yaml` that bnpm does not support are
  named in one warning instead of being ignored silently
  ([#30](https://github.com/kumarrishav/bnpm/issues/30)).
- `bnpm pack` and `bnpm publish` left out `bundleDependencies`. Bundled dependencies and what
  they depend on are now packed under `node_modules/`, as npm packs them
  ([#24](https://github.com/kumarrishav/bnpm/issues/24)).
- A trusted package with a `binding.gyp` and no `install` or `preinstall` script was not built.
  It now gets npm's implicit `node-gyp rebuild` ([#38](https://github.com/kumarrishav/bnpm/issues/38)).
- `.npmrc` settings `save-exact`, `save-prefix`, `ignore-scripts`, `lockfile=false` /
  `package-lock=false` and `min-release-age-exclude`; pnpm's `minimumReleaseAgeExclude` in
  `pnpm-workspace.yaml`; and `pnpm.packageExtensions` in package.json
  ([#52](https://github.com/kumarrishav/bnpm/issues/52), in part).
- npm and pnpm flags that scripts commonly use ([#51](https://github.com/kumarrishav/bnpm/issues/51)):
  `add -E/--save-exact`, `-O/--save-optional`, `--save-peer`, `--save-prefix <p>`,
  `--save-prod`, `-w/--workspace-root`; `--registry <url>`, `--omit dev|optional`,
  `-C/--dir/--prefix <dir>`, `--loglevel silent`, `--reporter silent`,
  `--no-frozen-lockfile`, `--prefer-frozen-lockfile`; `run --if-present`;
  `--include-workspace-root` and npm's `--workspace <name>` for recursive commands; and
  `--flag=value` for every flag that takes a value.
- `BNPM_NET_TRACE=1` prints the phases of every HTTP request (DNS, TCP, TLS, first byte,
  total), its size and URL, and how long loading libcurl took, for diagnosing slow installs.

### Changed

- `bnpm -r` and `--filter` run members that do not depend on each other at the same time, up
  to 4 at once, with each output line prefixed by the member's name, as pnpm does. Five
  independent one-second builds take about 2 s instead of 5 s. `--workspace-concurrency <n>`
  sets the limit (`1` restores one-by-one runs), and `--parallel` starts every member at once
  for `dev` and `watch` scripts ([#59](https://github.com/kumarrishav/bnpm/issues/59)).

### Performance

- A stalled download no longer holds up the whole install. A request that receives nothing for
  1.5 s gets a second copy on a fresh connection; whichever finishes first is used and the other
  is cancelled (at most 4 per install, so a slow network is not loaded further). With one
  tarball stalled for 5 s, an install went from about 5.4 s to about 2.0 s. `BNPM_HEDGE_MS`
  changes the wait, `0` turns it off ([#8](https://github.com/kumarrishav/bnpm/issues/8)).
- The project's own exactly pinned dependencies resolve sooner. bnpm used to fetch only the
  small version document for them, which the registry serves from its origin (about 130 ms on
  AWS); it now also requests the package document, which its CDN serves (about 45 ms for small
  packages), and uses whichever arrives first. `bnpm add <pkg>@<exact version>` on AWS: 181 ms
  → 89 ms (84 ms together with the Linux CA change). `BNPM_PIN_RACE=0` turns it off.
- Linux: TLS certificates are looked up by hash in `/etc/ssl/certs` instead of loading the
  whole CA bundle, when that folder has OpenSSL's hash links (Debian, Ubuntu, Alpine). On AWS
  (Ubuntu 24.04) this saved about 15 ms per `add` and 90 ms per clean install.
  `SSL_CERT_FILE` / `SSL_CERT_DIR` are still honoured, and `BNPM_CA=bundle` restores the
  bundle.
- macOS: libcurl is loaded only when a command needs the network, as on Linux. Every other
  command starts about 3.5 ms sooner: `bnpm run` 13.0 → 9.1 ms, a no-op `bnpm install`
  7.8 → 4.3 ms, `bnpm ls` 11.0 → 8.6 ms (Apple M-series, 150-run averages).
- `bnpm outdated` is about 2.4 times faster (Next.js app: 465 → 194 ms with a recent install,
  490 → 278 ms with an empty cache). It reuses packuments install cached in the last 5 minutes,
  revalidates older ones with their ETag, and asks for the registry's few-KB `/latest` document
  instead of a multi-MB packument for exact pins and for ranges that `latest` satisfies.
- Linux: installs from the store (lockfile and cache present, no `node_modules`) link packages
  on a 16-thread I/O pool instead of one thread per core. Linking waits on the disk more than on
  the CPU: on AWS (2 vCPUs, EBS) with a cold page cache, a Next.js app went from about 820–980
  ms to about 620 ms and an Astro app from about 650 to about 290 ms (Bun: 870 and 550 ms).
  `BNPM_LINK_THREADS` changes the count.
- Linux: whether the store's filesystem can reflink is decided once from its type (ext4 and
  tmpfs cannot) before the first package is linked, so the first packages no longer go
  through the slower per-file fallback.
- `bnpm install` no longer waits for the registry before using metadata cached more than 5
  minutes ago (stale-while-revalidate). It resolves with the cached documents at once while
  revalidating them all in parallel. If a document changed in a way that changes a pick, the
  install resolves once more with the fresh data, so the result is the same as before. `add`
  and `update` still revalidate first. If the registry errors or doesn't answer within 30
  seconds, the cached copies are kept and bnpm prints a warning saying how many documents it
  could not confirm. `BNPM_STALE_WHILE_REVALIDATE=0` turns it off
  ([#81](https://github.com/kumarrishav/bnpm/issues/81)).
- `bnpm add` and `bnpm update` open the registry connection (DNS, TCP, TLS) while the lockfile
  is still being read, instead of at the first request.

## 0.3.4 — 2026-12-29

### Security

- A dependency alias (or lockfile entry) named like `../../x` made bnpm create links, and
  remove what was there, outside `node_modules`. Such names are now refused everywhere:
  when resolving, when reading `bnpm-lock.json`, and before linking.
- An `.npmrc` token key without a trailing slash (`//host:_authToken`) also sent the token
  to other hosts and ports starting with the same text (`host.evil.example`, `host:8443`).

### Breaking

- The lockfile is written with `"lockfileVersion": 1`, the current format. 0.3.1 to 0.3.3
  wrote the same format with the number 2, and still read these lockfiles. Lockfiles
  written by 0.3.0 are no longer recognised: delete `bnpm-lock.json` and run
  `bnpm install` once. (#13)

### Fixed

- `--filter <member> add/remove/update` edits the selected workspace members instead of
  the root `package.json`, and a filter that matches nothing is an error. (#3, #12)
- `add`, `remove`, `update` and `install` run inside a workspace member use the workspace
  root, so there is one lockfile and `bnpm ci` keeps working. (#4, #12)
- Turning `--global-store` on or off relinks an existing `node_modules`. (#5, #12)
- `install.sh` installs `bnpx` (a shim for `bnpm dlx`) next to `bnpm`. (#6, #12)
- `bnpm pack` / `publish` use `.npmignore` whenever it exists, even empty, as npm does (an
  empty one used to fall back to `.gitignore`, leaving out build output such as `dist/`).
  An ignore file that cannot be read is an error instead of being treated as empty.
- When `node_modules/.bnpm/.layout` or `.links` cannot be written, bnpm warns and the next
  install relinks, instead of trusting a stale record.
- Leaving the hoisted layout fails clearly when the old `node_modules` cannot be removed.
- C layer: response bodies capped at 2 GiB; allocation failures handled; header lists freed
  after one-shot requests; tighter bounds checks in the tree writer and gzip stream.

### Project

- Contributor guide, security policy, code of conduct, issue and pull request templates.
- Sources moved under `src/` by area; CI runs lint, end-to-end and sanitizer checks.
- The docs site is published when a release is published, not on every merge.
- Merging a version bump releases it: Linux and macOS binaries are built, tested and
  attached, then the release is published and the docs site deployed. CI also runs on macOS.

## 0.3.3 — 2026-12-28

- Built with Blood 0.0.26; CI pinned to it.

## 0.3.2 — 2026-12-28

- `add` and `remove` link only what changed; `package.json` edits keep formatting.
- Workspaces: `**` in workspace globs, members linked by semver range as npm does,
  members' `peerDependencies` installed, `bnpm why` follows workspace dependencies, and
  the up-to-date check is no longer skipped when there are workspace links.
- `node_modules/.bnpm/.state` acts as a hidden lockfile when `bnpm-lock.json` is missing.
- Plain-HTTP registries are allowed for this machine and for hosts listed in
  `bnpm-allow-http` / `BNPM_ALLOW_HTTP`; tokens never go over plain HTTP elsewhere.
- Five install bug fixes; Linux libcurl loading fix.

## 0.3.1 — 2026-12-28

### Breaking

- The project-local isolated layout is the default. The global virtual store is opt-in
  (`--global-store`, `BNPM_GLOBAL_STORE=1`, `.npmrc global-virtual-store=true`).

### Security

- `publish` picks the `.npmrc` token by strict registry-prefix match. A substring match
  let a crafted `publishConfig.registry` URL receive another registry's token.

### Changed

- Version picking matches npm: deprecated versions are skipped when a non-deprecated one
  satisfies the range.
- Deterministic lockfiles and npm-parity fixes.
- `store prune` also removes packages no project uses.
- Linux release binaries are built by CI.

## 0.3.0 — 2026-12-28

- First public release: macOS arm64, Linux x64 and Linux arm64 binaries.
