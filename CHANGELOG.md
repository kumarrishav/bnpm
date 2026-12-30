# Changelog

All notable changes to bnpm. Versions follow [semver](https://semver.org); before 1.0.0,
a minor or patch release may contain breaking changes, which are listed under **Breaking**.

## Unreleased

### Fixed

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

- A project with its own required `peerDependencies` gets `peer` lines in `bnpm-lock.json`'s
  `specs`, so its lockfile must be refreshed once with `bnpm install` (`bnpm ci` reports it
  as out of date until then).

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
