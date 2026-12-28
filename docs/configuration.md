# Configuration

bnpm reads the same files as npm and pnpm, so existing projects need no changes.

## package.json

| Field | Effect |
|---|---|
| `dependencies`, `devDependencies`, `optionalDependencies` | What to install. Specs can be npm ranges, dist-tags, `npm:` aliases, `workspace:`, `link:`, `file:` (folders or `.tgz`), `catalog:`, tarball URLs, and git (`github:o/r#ref`, `o/r`, `git+https://...`, GitLab). |
| `trustedDependencies` (Bun) / `pnpm.onlyBuiltDependencies` | Packages allowed to run install scripts. Others are skipped, with a warning naming them. |
| `overrides` (npm) / `resolutions` (Yarn) / `pnpm.overrides` | Force versions. Supports `"pkg": "1.2.3"`, npm's nested `{"parent": {"pkg": "1.2.3"}}`, pnpm's `"parent>pkg"` and Yarn's `"**/pkg"`. |
| `patchedDependencies` (Bun) / `pnpm.patchedDependencies` | `"name@version": "patches/x.patch"`, applied on install. |
| `workspaces` (array or `{ packages, catalog, catalogs }`) | Workspace members and Bun-style catalogs. |
| `publishConfig.registry` | Where `bnpm publish` goes. |

## pnpm-workspace.yaml

`packages`, `catalog`, `catalogs`, `nodeLinker: hoisted` and `minimumReleaseAge` (in
minutes) are read.

## .npmrc

bnpm reads `~/.npmrc`, then the project's `.npmrc` (the project's wins).

```ini
registry=https://registry.example.com/
@acme:registry=https://npm.acme.dev/
//npm.acme.dev/:_authToken=${ACME_TOKEN}
node-linker=hoisted
```

Each token is sent only to URLs under its own registry prefix. `${VAR}` is expanded from
the environment.

## Environment variables

| Variable | Default | Effect |
|---|---|---|
| `BNPM_STORE` | `~/Library/Caches/bnpm/v1` (macOS), `~/.cache/bnpm/v1` (Linux) | Store, metadata cache and global virtual store |
| `BNPM_REGISTRY` | `.npmrc` or npmjs | Default registry |
| `NPM_TOKEN` | | Token for the default registry (sent to no other host) |
| `BNPM_LINKER` | `isolated` | `hoisted` for a flat layout |
| `BNPM_MINIMUM_RELEASE_AGE` | `0` | Minutes, as `--minimum-release-age` |
| `BNPM_GLOBAL_STORE` | auto | `0` forces the project-local layout; `1` forces the global store, even for Next.js |
| `BNPM_LOW_MEMORY` | `0` | `1`: very large packages unpack one at a time (about 20% less peak memory on Next.js, about 5% slower) |
| `BNPM_TRACE` | | With `-v`, print a per-request resolution timeline |

Network tuning knobs (`BNPM_NETWORK_CONNECTIONS`, `BNPM_STREAMS_PER_CONNECTION`,
`BNPM_TARBALL_WINDOW`, `BNPM_PINNED_DOCS`, `BNPM_PARALLEL_LATEST`, `BNPM_META_ENCODING`)
exist for experiments. Their defaults are the measured best.

## Layouts

- **Global virtual store** (default). One directory per package version and
  dependency-closure hash, shared by all projects. `node_modules` holds only symlinks, so a
  warm install takes milliseconds. Every package sees only its declared dependencies.
- **Project-local.** Used automatically for Next.js projects, because Turbopack only
  bundles files that really live inside the project. Also used when a trusted install
  script or a patch must modify a package, and with `--no-global-store`. The same isolated
  structure, with files hard-linked (Linux) or cloned (macOS) into
  `node_modules/.bnpm`.
- **Hoisted** (`--linker hoisted`). A flat npm-style tree with the same placement npm
  makes, for tools that need it.

## Lockfile

`bnpm-lock.json` records every resolved package with its integrity and tarball URL. It
also records the optional platform packages for *every* operating system and CPU, so a
lockfile written on macOS installs correctly on Linux. Remote (git or tarball) dependencies
carry their source URL and the integrity of the exact bytes downloaded.
