# Security policy

## Reporting a vulnerability

Please report vulnerabilities privately through
[GitHub security advisories](https://github.com/kumarrishav/bnpm/security/advisories/new)
on this repository, not in a public issue or pull request.

Include the bnpm version (`bnpm --version`), your operating system, and the steps or a
package that reproduces the problem. You should get a reply within a week. Fixes are
released as a new patch version and credited in the advisory unless you ask otherwise.

## Supported versions

bnpm is pre-release. Only the latest release gets security fixes.

## What counts

bnpm treats the registry, tarballs and package metadata as untrusted. Anything that breaks
the guarantees in [docs/security.md](docs/security.md) is in scope, for example:

- a tarball that writes outside its package folder, or is unpacked before its integrity is
  checked;
- a registry token sent to a host it does not belong to, or over plain HTTP;
- lifecycle scripts running when they should not;
- a lockfile install (`bnpm ci`) that installs something other than what was locked.

bnpm and the Blood toolchain have not had an independent audit yet; see the README.
