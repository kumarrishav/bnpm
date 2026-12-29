# Architecture

bnpm is a Blood package (`package.blood`) with one native file (`native/bnpm.c`) and a
vendored decompressor (`native/libdeflate`). Blood makes every decision: semver, metadata,
resolution, the store, layouts, the lockfile and the CLI. The C layer only binds operating
system facilities.

| Path | Role |
|---|---|
| `src/main.blood` | Entry point and command dispatch |
| `src/cli/` | Argument parsing, help text, settings from the environment and `.npmrc` |
| `src/commands/install.blood` | `install`/`ci`/`add`/`remove`/`update`: manifest edits, the no-op fast path, linking, lockfile and layout records |
| `src/commands/` | The other commands: run/exec/dlx and lifecycle scripts, pack/publish, patch/link, audit, list/why/outdated/init, store/cache |
| `src/project/` | Finding the project root; workspaces, globs and `--filter` selection |
| `src/install/` | Resolver (`resolve`), registry metadata and its cache (`metadata`), git/tarball/local dependencies (`remote`), fetch pipeline and extraction workers (`fetch`), platform checks, the dependency graph |
| `src/registry/` | Packument scanning, manifest decoding, version picking, metadata cache format (`meta`); `.npmrc` registries, scopes and tokens (`npmrc`) |
| `src/semver/` | npm-compatible semver ranges |
| `src/store/` | Integrity checking and streaming extraction into the content-addressed store; global virtual store entries (`gvs`: dependency-closure hashing, Tarjan SCCs for cycles) |
| `src/link/` | Isolated, project-local and hoisted `node_modules` layouts |
| `src/lockfile/` | `package.json` reading and `bnpm-lock.json` reading and writing |
| `src/manifest/` | Format-preserving `package.json` edits |
| `src/pack/` | npm-compatible file selection and deterministic tarballs |
| `src/sys/native.blood` | The declarations of the C functions Blood calls |
| `native/bnpm.c` | libcurl engine thread, SHA-512/SHA-1, inflate (libdeflate/zlib), gzip, file-system and process helpers |

## Install pipeline

```
package.json ─▶ resolver (main thread) ──metadata requests──▶ HTTP/2 engine thread (libcurl)
                   │ picks versions                      ◀──responses──┘
                   └──tarball requests (largest first)──▶ engine ──bodies──▶ extraction workers
                                                                              │ SHA-512 → inflate → tar → store
                                                                              ▼
                                       project-local copies (default) or global virtual store ──▶ node_modules
```

- **The resolver never waits on disk.** It runs on the main thread and only blocks on
  metadata. Extraction workers start with the first tarball request and take completed
  downloads from the engine's queue.
- **Metadata.**
  - npm's abbreviated packuments (`application/vnd.npm.install-v1+json`), brotli-compressed
    in transit.
  - A structural scanner finds each version object's bounds without parsing it. Only the
    picked version goes through Blood's strict JSON decoder.
  - Exact pins within a release family, and exact root dependencies, fetch the few-KB
    `/<name>/<version>` document instead of a packument that can be tens of MB (`next`'s
    is 26 MB).
  - Packuments are cached for 5 minutes (the registry's own max-age) and then revalidated
    with ETags. A resolution memo makes a repeated cold install with the same inputs free.
- **Determinism.** A version document only answers its own exact spec. Ranges always see
  the whole version list, so the lockfile never depends on which response arrived first.
- **Downloads.**
  - One HTTP/2 engine with up to 64 connections. A small tarball window while metadata is
    still flowing, then a wide one.
  - Retries use a fresh connection, and a 10-second stall limit replaces hung transfers.
- **Extraction.**
  - Packages up to 16 MB unpacked are inflated whole by libdeflate into a per-worker buffer
    that is reused. Larger ones use a per-thread buffer backed by huge pages.
  - Blood's tar reader validates every entry. Files are written with `openat` into a
    temporary folder that is atomically renamed into the store.
- **Linking.** See the layouts in [configuration.md](configuration.md).
  - In the default project-local layout, extraction workers copy each package into the
    project right after unpacking it.
  - On Linux the copy is one `linkat` per file and one `mkdirat` per directory, driven by
    the file listing (`<package>.files`) that extraction writes beside the package in the
    store, so no directory is scanned.
  - On macOS it is one `clonefile` per package.

## Lockfile

`bnpm-lock.json` is a JSON document with the spec lines it was resolved from, the importers
(root and workspace members), and one entry per package: version, resolved URL, integrity,
dependencies, bins, platform constraints, size, and for remote packages the source URL.
