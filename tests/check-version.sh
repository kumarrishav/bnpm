#!/bin/sh
# Fails unless package.blood, version.blood and native/version.h carry the same version, and,
# when a tag is given (the release workflow passes $GITHUB_REF_NAME), unless it is v<version>.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
pkg=$(sed -n 's/^    version: "\(.*\)"/\1/p' "$root/package.blood")
src=$(find "$root" -name version.blood -not -path '*/.blood/*' | head -1)
blood=$(sed -n 's/^pub const VERSION: str = "\(.*\)"/\1/p' "$src")
c=$(sed -n 's/^#define BNPM_VERSION "\(.*\)"/\1/p' "$root/native/version.h")
echo "package.blood=$pkg version.blood=$blood native/version.h=$c"
[ -n "$pkg" ] && [ "$pkg" = "$blood" ] && [ "$pkg" = "$c" ] || { echo "version mismatch" >&2; exit 1; }
if [ "${1:-}" != "" ] && [ "$1" != "v$pkg" ]; then echo "tag $1 does not match version $pkg" >&2; exit 1; fi
