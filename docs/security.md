# Security model

bnpm treats the registry, tarballs and package metadata as untrusted input.

## Transport and identity

- Every request is HTTPS with peer and host verification. Plain HTTP is allowed only to this
  machine (`localhost`, `127.0.0.1`, `[::1]`: local registries such as Verdaccio) and to hosts
  you list in `bnpm-allow-http` (`.npmrc`) or `BNPM_ALLOW_HTTP`. Redirects never downgrade
  to HTTP, and a URL with a user name (`http://localhost@other-host/`) is refused.
- Tokens are never sent over plain HTTP except to this machine, even to an allowed host:
  `publish` to a remote HTTP registry is refused rather than leaking the token.
- Registry tokens from `.npmrc` (`//host/path/:_authToken`) and `NPM_TOKEN` are sent only to
  URLs under that registry's prefix. Never to tarball hosts, git archive hosts or anywhere a
  redirect leads (curl does not forward custom `Authorization` headers to other hosts).
  A key without the trailing slash (`//host:_authToken`) covers `//host/` only, never
  `//host.other.example/` or another port.
- Scoped registries (`@scope:registry=`) route every request for that scope, so a private
  scope cannot be served by the public registry.

## Integrity

- Each tarball's SHA-512 (or, for very old packages, SHA-1) from the registry metadata is
  verified **before** anything is unpacked. A mismatch fails the install.
- Git and tarball-URL dependencies have the integrity of the exact bytes downloaded recorded
  in the lockfile. Later installs verify against it, so a moved branch or a swapped file is
  detected.
- The lockfile records the integrity of every package, so `bnpm ci` installs exactly what
  was locked.

## Extraction

Tarballs are read by Blood's validating tar reader in its strict mode:

- Entries with `..`, absolute paths, or paths that would escape the package are refused.
- Symlink and hard-link entries are never created.
- Files are written through directory handles (`openat`) inside a fresh temporary folder,
  which is published to the store with an atomic rename. A half-written package is never
  visible.
- Unpacked size is capped (1 GiB per package).
- Package and alias names become folders under `node_modules`, so a name must be `name` or
  `@scope/name` with no part that is empty, `.`, `..` or starts with `.`, and no backslash or
  control character. A dependency, lockfile entry or local link with any other name fails
  the install; nothing is written outside `node_modules`.
- Response bodies are capped at 2 GiB.

## Lifecycle scripts

- Dependency `preinstall`, `install` and `postinstall` scripts run only for packages listed
  in `trustedDependencies` or `pnpm.onlyBuiltDependencies`. bnpm names the ones it skipped.
- A project that runs trusted scripts, or applies patches, uses the project-local layout,
  so a script or patch can never modify a package shared with other projects in the global
  store.
- `--ignore-scripts` disables all scripts, the project's own included.
- Values passed to scripts (package name, version, paths) are shell-quoted.

## Supply-chain controls

- `--minimum-release-age <minutes>` (or `minimumReleaseAge` in `pnpm-workspace.yaml`)
  never picks a version younger than the cutoff. That gives the registry time to catch a
  malicious release before your install sees it.
- Git and tarball-URL dependencies bypass the registry's integrity and malware checks. Set
  `allow-git=root` / `allow-remote=root` in `.npmrc` to allow them only as the project's own
  dependencies (and workspace members' own), refusing a registry package whose dependencies
  point at git or a URL, as npm 12 does; `none` refuses them entirely. The default, `all`,
  allows them everywhere, as bnpm 0.3 did.
- `bnpm audit` checks every locked version against the registry's advisory database.
- `bnpm pack` never includes `.npmrc`, and `bnpm publish` refuses `"private": true`
  packages.

## Reporting

Please report vulnerabilities privately through GitHub's security advisories on this
repository rather than in a public issue.
