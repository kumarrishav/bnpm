# bnpm

A fast, secure Node.js package manager written in [Blood](https://github.com/anomalyco/blood).

```sh
blood build bnpm.main -o ./bnpm
./bnpm install            # or: i, ci, add <pkg>[@range] [-D]
```

Flags: `--frozen-lockfile`, `--prod`, `--prefer-offline`, `--ignore-scripts`, `--no-optional`, `-v`.
Env: `BNPM_STORE`, `BNPM_REGISTRY`, `NPM_TOKEN`.

## Design

- **Blood** does all decisions: npm semver (`semver.blood`), packument scanning and version
  picking (`meta.blood`), the pipelined resolver/fetcher (`install.blood`), integrity checks and
  safe extraction into a content-addressed store (`store.blood`), the isolated linker
  (`link.blood`), the lockfile (`lock.blood`) and the CLI (`main.blood`).
- **`native/bnpm.c`** (the only C) binds the OS's audited libraries and syscalls: libcurl
  (HTTP/2 multiplexing, TLS) on a background thread, CommonCrypto/OpenSSL SHA-512,
  `clonefile`, `symlink`, `posix_spawn`.
- Store: one unpacked directory per tarball digest, published by atomic rename; linking a
  package is one `clonefile` (APFS copy-on-write) call.
- Layout: pnpm-compatible isolated `node_modules/.bnpm/<name@ver>/node_modules/<name>`.

## Security defaults

HTTPS only; SHA-512 SRI verified before unpacking; tar entries with `..`, absolute paths or
writes through symlinks refused; tarball symlinks/hardlinks never materialized; dependency
lifecycle scripts blocked unless listed in `trustedDependencies` / `pnpm.onlyBuiltDependencies`.

## Tests

`blood test` runs semver, metadata, store and security suites (tampered tarball, path traversal).
