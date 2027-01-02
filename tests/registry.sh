#!/bin/sh
# Registry commands against a local Verdaccio (needs Node.js and network for npx): login
# (legacy), whoami, publish, view, dist-tag, deprecate, unpublish, logout. Nothing reaches
# registry.npmjs.org or a real account.
#   tests/registry.sh ./bnpm
# npm's web login and `owner add/rm` are not covered: Verdaccio does not implement them.
set -eu
bin=$(cd "$(dirname "${1:?usage: tests/registry.sh path/to/bnpm}")" && pwd)/$(basename "$1")
work=$(mktemp -d "${TMPDIR:-/tmp}/bnpm-reg.XXXXXX")
port=${BNPM_TEST_REGISTRY_PORT:-4899}
R="http://127.0.0.1:$port/"
cat > "$work/config.yaml" <<EOF
storage: $work/storage
auth:
  htpasswd:
    file: $work/htpasswd
    max_users: 100
uplinks: {}
packages:
  '**':
    access: \$all
    publish: \$authenticated
    unpublish: \$authenticated
listen: 127.0.0.1:$port
log: { type: stdout, format: pretty, level: error }
EOF
npx -y verdaccio@6.1.6 --config "$work/config.yaml" > "$work/verdaccio.log" 2>&1 & srv=$!
trap 'kill $srv 2>/dev/null; rm -rf "$work"' EXIT
i=0; until curl -sf "${R}-/ping" >/dev/null 2>&1; do i=$((i + 1)); [ $i -lt 90 ] || { echo "verdaccio did not start" >&2; exit 1; }; sleep 1; done
export HOME="$work/home" BNPM_STORE="$work/store"; mkdir -p "$HOME" "$work/pkg"; cd "$work/pkg"
fail() { echo "FAILED: $1" >&2; exit 1; }
pass=0; ok() { pass=$((pass + 1)); echo "$1 ... ok"; }

if "$bin" whoami --registry "$R" >/dev/null 2>&1; then fail "whoami without a login should fail"; fi
printf 'alice\nsecret-pw\n' | "$bin" login --registry "$R" >/dev/null
[ "$("$bin" whoami --registry "$R")" = alice ] || fail "whoami after login"
[ "$(ls -l "$HOME/.npmrc" | cut -c1-10)" = "-rw-------" ] || fail ".npmrc with the token is readable by others"
ok "login (legacy) and whoami"

echo '{"name":"bnpm-reg-test","version":"1.0.0"}' > package.json; echo 'module.exports = 1' > index.js
"$bin" publish --registry "$R" >/dev/null
"$bin" pkg set version=1.1.0; "$bin" publish --registry "$R" >/dev/null
"$bin" pkg set version=2.0.0-beta.0; "$bin" publish --registry "$R" --tag beta >/dev/null
[ "$("$bin" view bnpm-reg-test version --registry "$R")" = 1.1.0 ] || fail "view version is the latest tag"
[ "$("$bin" view bnpm-reg-test@beta version --registry "$R")" = 2.0.0-beta.0 ] || fail "view @beta"
ok "publish and view"

"$bin" dist-tag add bnpm-reg-test@1.0.0 stable --registry "$R" >/dev/null
"$bin" dist-tag ls bnpm-reg-test --registry "$R" | grep -qx 'stable: 1.0.0' || fail "dist-tag add"
"$bin" dist-tag rm bnpm-reg-test stable --registry "$R" >/dev/null
"$bin" dist-tag ls bnpm-reg-test --registry "$R" | grep -q stable && fail "dist-tag rm"
if "$bin" dist-tag rm bnpm-reg-test latest --registry "$R" >/dev/null 2>&1; then fail "removing latest should fail"; fi
ok "dist-tag add, ls, rm"

"$bin" deprecate 'bnpm-reg-test@<1.1.0' 'use 1.1' --registry "$R" >/dev/null
[ "$("$bin" view bnpm-reg-test@1.0.0 deprecated --registry "$R")" = 'use 1.1' ] || fail "deprecate"
[ -z "$("$bin" view bnpm-reg-test@1.1.0 deprecated --registry "$R")" ] || fail "deprecate touched 1.1.0"
"$bin" deprecate 'bnpm-reg-test@1.0.0' '' --registry "$R" >/dev/null
[ -z "$("$bin" view bnpm-reg-test@1.0.0 deprecated --registry "$R")" ] || fail "an empty message should lift the deprecation"
ok "deprecate and lift"

"$bin" unpublish bnpm-reg-test@1.1.0 --registry "$R" >/dev/null
[ "$("$bin" view bnpm-reg-test version --registry "$R")" = 1.0.0 ] || fail "latest should move to 1.0.0"
if "$bin" unpublish bnpm-reg-test --registry "$R" >/dev/null 2>&1; then fail "unpublishing everything needs --force"; fi
"$bin" unpublish bnpm-reg-test --force --registry "$R" >/dev/null
if "$bin" view bnpm-reg-test --registry "$R" >/dev/null 2>&1; then fail "the package should be gone"; fi
ok "unpublish a version, then the package with --force"

"$bin" logout --registry "$R" >/dev/null
grep -q _authToken "$HOME/.npmrc" && fail "logout left the token"
if "$bin" whoami --registry "$R" >/dev/null 2>&1; then fail "whoami after logout should fail"; fi
ok "logout"
echo "registry: $pass checks passed"
