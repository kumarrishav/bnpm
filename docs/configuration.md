# Configuration

bnpm reads the same files as npm and pnpm, so existing projects need no changes.

## package.json

| Field | Effect |
|---|---|
| `dependencies`, `devDependencies`, `optionalDependencies` | What to install. Specs can be npm ranges, dist-tags, `npm:` aliases, `workspace:`, `link:`, `file:` (folders or `.tgz`), `catalog:`, tarball URLs, and git (`github:o/r#ref`, `o/r`, `git+https://...`, GitLab). `link:` folders and workspace members are symlinked. A `file:` folder is packed as `bnpm pack` would (its `files` list and `.npmignore` apply) and installed like a registry package, with its own dependencies, as pnpm does; it is packed again on every install, so edits show up. `bin` commands of all of them are linked into `node_modules/.bin`. |
| `peerDependencies` | The project's own required peers are installed too, as npm, pnpm and Bun do, unless `peerDependenciesMeta` marks them optional or they are also listed above (then that listing decides, so `--prod` skips a peer that is also a devDependency). |
| `trustedDependencies` (Bun) / `pnpm.onlyBuiltDependencies` | Packages allowed to run install scripts. Others are skipped, with a warning naming them. |
| `overrides` (npm) / `resolutions` (Yarn) / `pnpm.overrides` | Force versions. Supports `"pkg": "1.2.3"`, npm's nested `{"parent": {"pkg": "1.2.3"}}`, pnpm's `"parent>pkg"` and Yarn's `"**/pkg"`. A value of `catalog:` (or `catalog:<name>`) takes the version from that catalog, as in pnpm. |
| `dependenciesMeta` (pnpm) | `"<name>": {"injected": true}` installs a workspace member as a copy (see [workspaces](/guide/workspaces)). `"<name>": {"optional": true}` skips a direct dependency on platforms it cannot be installed on, like an `optionalDependencies` entry, while it stays in its own group (a devDependency is still left out by `--prod`); a version that cannot be resolved still fails. |
| `patchedDependencies` (Bun) / `pnpm.patchedDependencies` | `"name@version": "patches/x.patch"`, applied on install. |
| `pnpm.packageExtensions` | Dependencies a package forgot to declare: `{"react-redux@7": {"peerDependencies": {"react-dom": "*"}}}`. The key is a name or `name@range`; `dependencies`, `optionalDependencies` and `peerDependencies` can be added, and the package's own entries win. |
| `workspaces` (array or `{ packages, catalog, catalogs }`) | Workspace members and Bun-style catalogs. |
| `engines.node` | Checked against the `node` on `PATH` for the project and each workspace member: a warning, or an error with `engine-strict=true` in `.npmrc`. |
| `packageManager` | `"bnpm@0.4.1"`: a warning when this bnpm is not a compatible version (`^0.4.1`; before 1.0 a different minor version is not), and bnpm installs anyway. Another package manager (`"pnpm@10.…"`): a warning, and bnpm installs anyway. |
| `devEngines` | npm's `devEngines.packageManager` and `devEngines.runtime` (`node`), an object or a list. A version that does not match is a warning, or an error with `engine-strict=true` or `"onFail": "error"`; `"onFail": "ignore"` skips the check. Naming only other package managers is a warning. |
| `publishConfig.registry` | Where `bnpm publish` goes. |

## pnpm-workspace.yaml

`packages`, `catalog`, `catalogs`, `nodeLinker: hoisted`, `minimumReleaseAge` (in
minutes) and `minimumReleaseAgeExclude` (names or globs such as `@acme/*` that the minimum age
does not apply to) are read.

## .npmrc

bnpm reads `~/.npmrc`, then the project's `.npmrc` (the project's wins).

```ini
registry=https://registry.example.com/
@acme:registry=https://npm.acme.dev/
//npm.acme.dev/:_authToken=${ACME_TOKEN}
node-linker=hoisted
bnpm-allow-http=npm.corp.internal
save-exact=true                  # bnpm add writes 1.2.3 (or save-prefix=~ for ~1.2.3)
ignore-scripts=true              # installs run no lifecycle scripts
package-lock=false               # no bnpm-lock.json (pnpm's lockfile=false works too)
min-release-age-exclude=@acme/*  # comma-separated, like pnpm's minimumReleaseAgeExclude
allow-git=root                   # git dependencies: all (default), root (only the project's own), none
allow-remote=root                # tarball-URL dependencies: the same choices

package-import-method=auto       # auto, clone, clone-or-copy, hardlink, copy (see below)
```

Flags on the command line (`-E`, `--save-prefix`, `--ignore-scripts`) win over these.

These are the keys bnpm reads, plus `global-virtual-store` and `engine-strict`. An install
names any other key in the project's `.npmrc` (and any `pnpm-workspace.yaml` setting it does
not read) in one warning, so you know it has no effect. `fund`, `audit`, `loglevel`,
`progress`, `color` and `update-notifier` only change npm's own output and are not listed.

### Peer dependencies

bnpm installs a package's missing peer dependencies and warns about wrong versions, as pnpm
and npm do by default. These settings change that (the pnpm and npm spellings both work):

| Setting | Effect |
| --- | --- |
| `auto-install-peers=false` (`.npmrc`), `autoInstallPeers: false` (pnpm-workspace.yaml), `--omit peer` | Do not install missing peers; warn about them instead |
| `legacy-peer-deps=true` (npm) | Do not install missing peers, and do not warn about peers at all |
| `strict-peer-dependencies=true` (`.npmrc`), `strictPeerDependencies: true` (pnpm-workspace.yaml) | A missing or wrong-version peer fails the install |

A peer the project or another package provides is always linked. Changing one of these
settings makes the next install resolve again, as the lockfile records it.

### Hoisting into the root node_modules

In the default isolated layout, a package sees only what it declares, and the root
`node_modules` holds only your own dependencies. Some tools load packages they never declared
(older ESLint plugin setups, for example). pnpm's settings for that work in bnpm:

```ini
public-hoist-pattern[]=*eslint*      # link matching packages into the root node_modules too
public-hoist-pattern[]=!eslint-config-legacy   # ! excludes
shamefully-hoist=true                # every package (same as the pattern *)
```

`publicHoistPattern` and `shamefullyHoist` in `pnpm-workspace.yaml` work too. Nothing is hoisted
by default. Your own dependencies always win, and each name is hoisted once (your version when
you depend on it, else the first one resolved). For a fully flat, npm-style tree, use
`--linker hoisted` instead.

### Corporate networks

```ini
proxy=http://proxy.corp:3128          # for http:// URLs (also: http-proxy)
https-proxy=http://proxy.corp:3128    # for https:// URLs (falls back to proxy)
noproxy=localhost,.corp.internal      # hosts that bypass the proxy
cafile=/etc/ssl/corp-ca.pem           # trust these CAs instead of the system's
//npm.corp.internal/:_auth=dXNlcjpwYXNz          # basic auth: base64 of user:password
//npm.corp.internal/:username=me                  # or username + base64 _password
//npm.corp.internal/:_password=c2VjcmV0
//npm.corp.internal/:strict-ssl=false            # skip certificate checks for this host only
```

`ca` (or repeated `ca[]`) takes the certificates inline, as npm writes them; they replace the
system's CAs like `cafile`. The `HTTPS_PROXY`, `HTTP_PROXY` and `NO_PROXY` environment variables
work too when `.npmrc` sets no proxy.

Two npm settings are ignored with a warning, because they apply to every registry at once:

- `strict-ssl=false`: turn off certificate checks per host instead, as above.
- A token or password without a registry (`_authToken=…`, `_auth=…`, `username=…`), as pnpm 13
  ignores it: write `//registry.example.com/:_authToken=…`.

Each token is sent only to URLs under its own registry prefix. `${VAR}` is expanded from
the environment.

bnpm fetches over HTTPS. A registry on this machine (`http://localhost:4873/`, such as
Verdaccio) works as is; any other plain-HTTP host must be listed in `bnpm-allow-http`
(comma-separated), as Yarn's `unsafeHttpWhitelist` does. npm, pnpm and Bun allow any HTTP
registry. Tokens are never sent over plain HTTP to another host.

## Environment variables

| Variable | Default | Effect |
|---|---|---|
| `BNPM_STORE` | `~/Library/Caches/bnpm/v1` (macOS), `~/.cache/bnpm/v1` (Linux) | Store, metadata cache and global virtual store |
| `BNPM_HOME` | `~/.bnpm` | Global installs (`bnpm add -g`): packages in `global/`, commands in `bin/` |
| `BNPM_REGISTRY` | `.npmrc` or npmjs | Default registry |
| `NPM_TOKEN` | | Token for the default registry (sent to no other host) |
| `BNPM_LINKER` | `isolated` | `hoisted` for a flat layout |
| `BNPM_ALLOW_HTTP` | | Extra plain-HTTP registry hosts, comma-separated (added to `bnpm-allow-http`) |
| `BNPM_MINIMUM_RELEASE_AGE` | `0` | Minutes, as `--minimum-release-age` |
| `BNPM_GLOBAL_STORE` | `0` | `1` uses the global virtual store (as `--global-store`); `0` forces the project-local layout |
| `BNPM_LOW_MEMORY` | `0` | `1`: very large packages unpack one at a time (about 20% less peak memory on Next.js, about 5% slower) |
| `BNPM_CA` | | Linux: `bundle` verifies TLS with the CA bundle file instead of the hashed `/etc/ssl/certs` folder (used by default when it has hash links) |
| `BNPM_LINK_THREADS` | `16` | Threads that copy packages from the store into `node_modules` (linking waits on the disk more than on the CPU) |
| `BNPM_HEDGE_MS` | `1500` | A download that receives nothing for this long gets a second copy on a fresh connection, and whichever finishes first is used (at most 4 per install); `0` turns this off |
| `BNPM_STALE_WHILE_REVALIDATE` | `1` | `0`: `install` waits for the registry to confirm metadata cached more than 5 minutes ago before using it, as `add` and `update` always do. With it on, a registry error or a check still unanswered after 30 seconds keeps the cached copy and prints a warning |
| `BNPM_TRACE` | | With `-v`, print a per-request resolution timeline |
| `BNPM_NET_TRACE` | | `1`: print, for every HTTP request, when it finished and its DNS, TCP, TLS, first-byte and total times, size and URL, plus libcurl's load and init time (on stderr) |

Network tuning knobs (`BNPM_PIN_RACE`, `BNPM_NETWORK_CONNECTIONS`, `BNPM_STREAMS_PER_CONNECTION`,
`BNPM_TARBALL_WINDOW`, `BNPM_PINNED_DOCS`, `BNPM_PARALLEL_LATEST`, `BNPM_META_ENCODING`)
exist for experiments. Their defaults are the measured best.

## How packages are copied into node_modules

`package-import-method` in `.npmrc` (or `packageImportMethod` in `pnpm-workspace.yaml`) is
pnpm's setting of the same name:

| Value | Linux | Effect |
| --- | --- | --- |
| `auto` (default) | clone where the file system can (btrfs, XFS), hard link otherwise (ext4) | fastest |
| `clone` | clone, and fail where the file system cannot | safe and fast, or an error |
| `clone-or-copy` | clone, copy where the file system cannot | always safe |
| `hardlink` | hard link | fastest, uses no extra disk |
| `copy` | copy | always safe, uses the most disk and time |

A hard link is the store's own file. Editing a file in `node_modules` (to debug, or with
patch-package) then changes it for every project on the machine that uses that package.
`clone` and `copy` give each project its own copy. On macOS bnpm always clones (APFS), which is
already an independent copy, so this setting has no effect there. For dependency patches,
prefer `bnpm patch`, which never touches the store.

## Layouts

- **Project-local isolated** (default, like pnpm's). Every package is cloned (macOS; Linux on
  btrfs and XFS) or hard-linked (Linux on ext4) from the store into `node_modules/.bnpm`, as
  soon as it is unpacked. See `package-import-method` below.
  Every package sees only its declared dependencies, and every file really lives inside the
  project, so all bundlers work, including Turbopack, which refuses files outside the
  project.
- **Global virtual store** (opt-in: `--global-store`, `BNPM_GLOBAL_STORE=1`,
  `global-virtual-store=true` in `.npmrc`, or pnpm's `virtualStoreType: global` in
  `pnpm-workspace.yaml`). One directory per package version and dependency-closure hash,
  shared by all projects. `node_modules` holds only symlinks, so a warm install takes
  milliseconds. Don't use it with bundlers that refuse files outside the project
  (Next.js 16 builds, `next dev --turbopack`). Projects that run trusted install scripts
  or apply patches always use the project-local layout, so a shared package is never
  modified.
- **Hoisted** (`--linker hoisted`). A flat npm-style tree with the same placement npm
  makes, for tools that need it.

## Warnings

When bnpm resolves versions it warns about:

- a peer dependency at a version outside the range a package asks for, or a required peer that is missing;
- deprecated versions: each direct dependency with npm's message, and the others in one summary line.

A repeat install that reuses the lockfile does not resolve again, so it repeats no warnings.

## Lockfile

`bnpm-lock.json` records every resolved package with its integrity and tarball URL. It
also records the optional platform packages for *every* operating system and CPU, so a
lockfile written on macOS installs correctly on Linux. Remote (git or tarball) dependencies
carry their source URL and the integrity of the exact bytes downloaded.
