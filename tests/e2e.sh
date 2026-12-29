#!/bin/sh
# End-to-end checks against the public npm registry: installs, lockfiles, workspaces and
# layout switching, run with a real bnpm binary and Node.js.
#   tests/e2e.sh ./bnpm
# Uses a fresh store and temporary projects; nothing outside them is touched.
set -eu
bin=$(cd "$(dirname "${1:?usage: tests/e2e.sh path/to/bnpm}")" && pwd)/$(basename "$1")
work=$(mktemp -d "${TMPDIR:-/tmp}/bnpm-e2e.XXXXXX")
trap 'rm -rf "$work"' EXIT
export BNPM_STORE="$work/store"
unset BNPM_GLOBAL_STORE BNPM_LINKER || true
pass=0

step() { printf '%s ... ' "$1"; }
ok() { pass=$((pass + 1)); echo ok; }
fail() { echo "FAILED: $1" >&2; exit 1; }
has() { grep -q "$2" "$1" || fail "$1 should contain $2"; }
lacks() { if grep -q "$2" "$1"; then fail "$1 should not contain $2"; fi; }
req() { (cd "$1" && node -e "require('$2')") || fail "require('$2') in $1"; }

# --- a single project -------------------------------------------------------------------
p="$work/single"; mkdir -p "$p"; cd "$p"
echo '{"name":"single","version":"1.0.0","dependencies":{"chalk":"^4","is-number":"github:jonschlinkert/is-number#7.0.0"}}' > package.json

step "install from the registry and git"
"$bin" install >/dev/null; req . chalk; req . is-number; [ -f bnpm-lock.json ] || fail "no lockfile"
has bnpm-lock.json '"lockfileVersion": 1'; ok

step "ci reproduces the lockfile"
cp bnpm-lock.json "$work/lock.before"; rm -rf node_modules
"$bin" ci >/dev/null; req . chalk; cmp -s bnpm-lock.json "$work/lock.before" || fail "ci changed the lockfile"; ok

step "add and remove"
"$bin" add ms@2.1.3 >/dev/null; has package.json '"ms"'; req . ms
"$bin" remove ms >/dev/null; lacks package.json '"ms"'; [ ! -e node_modules/ms ] || fail "ms still linked"; ok

step "global store on and off relinks"
"$bin" install --global-store >/dev/null; req . chalk
[ "$(cat node_modules/.bnpm/.layout)" = global ] || fail "layout not recorded as global"
"$bin" install --no-global-store >/dev/null; req . chalk
[ "$(cat node_modules/.bnpm/.layout)" = isolated ] || fail "layout not recorded as isolated"; ok

step "a dependency name that leaves node_modules is refused"
mkdir -p "$work/esc/proj"; cd "$work/esc/proj"
echo '{"name":"esc","dependencies":{"../../escaped":"npm:ms@2.1.3"}}' > package.json
if "$bin" install >/dev/null 2>&1; then fail "expected an error"; fi
[ ! -e "$work/esc/escaped" ] && [ ! -L "$work/esc/escaped" ] || fail "a link was created outside the project"; ok

step "add flags: -E, --save-prefix=, -O, --save-peer; run --if-present; -C"
mkdir -p "$work/flags"; cd "$work/flags"; echo '{"name":"flags","version":"1.0.0","scripts":{"hi":"echo hi"}}' > package.json
"$bin" add -E ms >/dev/null; has package.json '"ms":"2.1.3"'
"$bin" add --save-prefix=~ left-pad@1 >/dev/null; has package.json '"left-pad":"~1.3.0"'
"$bin" add -O picocolors@1 >/dev/null; has package.json '"optionalDependencies":{"picocolors"'
"$bin" add --save-peer is-number@7 >/dev/null; has package.json '"peerDependencies":{"is-number"'
"$bin" run nope --if-present || fail "--if-present should exit 0"
[ "$(cd / && "$bin" -C "$work/flags" run hi)" = hi ] || fail "-C did not run in the folder"; ok

step ".npmrc save-exact, package-lock=false and pnpm.packageExtensions"
mkdir -p "$work/rc"; cd "$work/rc"
echo '{"name":"rc","version":"1.0.0","pnpm":{"packageExtensions":{"debug@4":{"dependencies":{"left-pad":"1.3.0"}}}}}' > package.json
printf 'save-exact=true\npackage-lock=false\n' > .npmrc
"$bin" add debug@^4.3.0 >/dev/null; has package.json '"debug":"4.'; lacks package.json '"debug":"^'
[ ! -e bnpm-lock.json ] || fail "package-lock=false still wrote a lockfile"
ls node_modules/.bnpm | grep -q '^left-pad@1.3.0$' || fail "packageExtensions did not add left-pad"; ok

# --- a workspace ------------------------------------------------------------------------
w="$work/ws"; mkdir -p "$w/apps/web" "$w/apps/api"; cd "$w"
echo '{"name":"ws","private":true,"workspaces":["apps/*"]}' > package.json
echo '{"name":"web","version":"1.0.0","dependencies":{"ms":"^2"}}' > apps/web/package.json
echo '{"name":"api","version":"1.0.0"}' > apps/api/package.json
"$bin" install >/dev/null

step "--filter add edits only the member"
"$bin" --filter web add picocolors@1 >/dev/null
has apps/web/package.json picocolors; lacks package.json picocolors; lacks apps/api/package.json picocolors; ok

step "--filter that matches nothing is an error"
if "$bin" --filter nope add ms >/dev/null 2>&1; then fail "expected an error"; fi; lacks package.json '"ms"'; ok

step "--filter remove"
"$bin" --filter web remove picocolors >/dev/null; lacks apps/web/package.json picocolors; ok

step "add inside a member keeps one lockfile"
(cd apps/api && "$bin" add ms@2.1.3 >/dev/null)
has apps/api/package.json '"ms"'; [ ! -e apps/api/bnpm-lock.json ] || fail "second lockfile in apps/api"
rm -rf node_modules apps/*/node_modules; "$bin" ci >/dev/null; req apps/api ms; ok

echo "e2e: $pass checks passed"
