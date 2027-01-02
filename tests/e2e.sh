#!/bin/sh
# End-to-end checks against the public npm registry: installs, lockfiles, workspaces and
# layout switching, run with a real bnpm binary and Node.js.
#   tests/e2e.sh ./bnpm
# Uses a fresh store and temporary projects; nothing outside them is touched.
set -eu
here=$(cd "$(dirname "$0")" && pwd)
bin=$(cd "$(dirname "${1:?usage: tests/e2e.sh path/to/bnpm}")" && pwd)/$(basename "$1")
work=$(mktemp -d "${TMPDIR:-/tmp}/bnpm-e2e.XXXXXX")
trap 'rm -rf "$work"' EXIT
work=$(cd "$work" && pwd -P) # resolved (macOS: /var is /private/var), as bnpm reports paths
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

step "install <pkg> adds it, like npm"
"$bin" install ms@2.1.3 >/dev/null; has package.json '"ms"'; req . ms
"$bin" i -D picocolors@1 >/dev/null; grep -A2 devDependencies package.json | grep -q picocolors || fail "picocolors not in devDependencies"
if "$bin" ci ms >/dev/null 2>&1; then fail "ci with a package should fail"; fi
"$bin" remove ms picocolors >/dev/null; ok

step "the project's own peerDependencies and a file: folder's commands"
mkdir -p "$p/tool"; echo '{"name":"tool","version":"1.0.0","bin":"cli.js"}' > "$p/tool/package.json"
printf '#!/usr/bin/env node\nconsole.log("tool ok")\n' > "$p/tool/cli.js"
cp package.json "$work/single.json"
echo '{"name":"single","version":"1.0.0","dependencies":{"chalk":"^4","is-number":"github:jonschlinkert/is-number#7.0.0","tool":"file:./tool"},"peerDependencies":{"ms":"^2"}}' > package.json
"$bin" install >/dev/null; req . ms; [ "$(./node_modules/.bin/tool)" = "tool ok" ] || fail "tool command not linked"
cp "$work/single.json" package.json; "$bin" install >/dev/null; ok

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

step "exec --, offline installs, and unsupported flags fail"
p="$work/single"; cd "$p"
[ "$("$bin" exec -- node -e 'console.log(1)')" = 1 ] || fail "exec -- should drop the separator"
rm -rf node_modules; "$bin" install --offline >/dev/null; req . chalk
mkdir -p "$work/off"; cd "$work/off"; echo '{"name":"off","dependencies":{"left-pad":"1.3.0"}}' > package.json
if BNPM_STORE="$work/empty-store" "$bin" install --offline >/dev/null 2>&1; then fail "--offline with an empty cache should fail"; fi
if "$bin" install --dry-run >/dev/null 2>&1; then fail "install --dry-run should be refused"; fi
[ ! -e bnpm-lock.json ] || fail "a refused command wrote a lockfile"
if "$bin" version patch >/dev/null 2>&1; then fail "version patch should fail until it is implemented"; fi; ok

step "a subfolder finds the project; scripts get npm's environment"
p="$work/single"; mkdir -p "$p/src/deep"; cd "$p/src/deep"
cp "$p/package.json" "$work/single.json"
echo '{"name":"single","version":"1.0.0","config":{"port":"8080"},"scripts":{"env":"echo $INIT_CWD $npm_package_config_port $npm_package_json"},"dependencies":{"chalk":"^4","is-number":"github:jonschlinkert/is-number#7.0.0"}}' > "$p/package.json"
out=$("$bin" run env)
[ "$out" = "$p/src/deep 8080 $p/package.json" ] || fail "unexpected script environment: $out"
cp "$work/single.json" "$p/package.json"; cd "$p"; ok

step "engines, unsupported settings and peer warnings"
mkdir -p "$work/warn"; cd "$work/warn"
echo '{"name":"warn","engines":{"node":">=999"},"dependencies":{"react":"17.0.2","react-dom":"18.3.1"}}' > package.json
printf 'dedupe-peer-dependents=true\nfund=false\n' > .npmrc
"$bin" install > "$work/warn.out" 2>&1
has "$work/warn.out" 'needs node >=999'; has "$work/warn.out" 'dedupe-peer-dependents'; lacks "$work/warn.out" 'fund'
has "$work/warn.out" 'react-dom@18.3.1 wants peer react@'
echo 'engine-strict=true' >> .npmrc; rm -rf node_modules bnpm-lock.json
if "$bin" install >/dev/null 2>&1; then fail "engine-strict should fail the install"; fi; ok

step "pack includes bundleDependencies and their dependencies"
mkdir -p "$work/bundle"; cd "$work/bundle"
echo '{"name":"bundle","version":"1.0.0","dependencies":{"debug":"4.3.4"},"bundleDependencies":["debug"]}' > package.json
"$bin" install >/dev/null; "$bin" pack >/dev/null
tar -tzf bundle-1.0.0.tgz > "$work/bundle.list"
has "$work/bundle.list" 'package/node_modules/debug/package.json'; has "$work/bundle.list" 'package/node_modules/ms/package.json'; ok

step "build approvals: skipped, approve-builds, deny, pnpm-workspace.yaml"
mkdir -p "$work/builds"; cd "$work/builds"; echo '{"name":"builds","version":"1.0.0","dependencies":{"es5-ext":"0.10.64"}}' > package.json
built() { find -L node_modules -maxdepth 6 -name .bnpm-built 2>/dev/null | grep -c . || true; }
"$bin" install > "$work/builds.out" 2>&1; has "$work/builds.out" 'approve-builds es5-ext'; [ "$(built)" = 0 ] || fail "an unapproved package was built"
"$bin" approve-builds --all >/dev/null 2>&1; has package.json '"allowScripts":{"es5-ext":true}'; [ "$(built)" != 0 ] || fail "approve-builds did not build es5-ext"
rm -rf node_modules; "$bin" approve-builds '!es5-ext' >/dev/null; "$bin" install > "$work/builds.out" 2>&1
lacks "$work/builds.out" 'Ignored build'; [ "$(built)" = 0 ] || fail "a denied package was built"
rm -rf node_modules package.json bnpm-lock.json; echo '{"name":"builds","version":"1.0.0","dependencies":{"es5-ext":"0.10.64"}}' > package.json
printf 'packages:\n  - "."\n' > pnpm-workspace.yaml; "$bin" install >/dev/null 2>&1
printf 'packages:\n  - "."\nallowBuilds:\n  es5-ext: true\n' > pnpm-workspace.yaml; "$bin" install >/dev/null 2>&1
[ "$(built)" != 0 ] || fail "a hand-edited allowBuilds was not noticed"; ok

step "rebuild runs approved install scripts again, and only for installed packages"
"$bin" rebuild > "$work/rebuild.out" 2>&1; has "$work/rebuild.out" '1 scripts'
"$bin" rebuild es5-ext > "$work/rebuild.out" 2>&1; has "$work/rebuild.out" '1 scripts'
if "$bin" rebuild not-installed > "$work/rebuild.out" 2>&1; then fail "rebuild of a package that is not installed should fail"; fi
has "$work/rebuild.out" 'not-installed is not installed'
if "$bin" rebuild --ignore-scripts >/dev/null 2>&1; then fail "rebuild --ignore-scripts should fail"; fi; ok

step "prune removes what the lockfile does not list; --prod keeps the full lockfile"
mkdir -p "$work/prune"; cd "$work/prune"
echo '{"name":"prune","version":"1.0.0","dependencies":{"ms":"2.1.3"},"devDependencies":{"left-pad":"1.3.0"}}' > package.json
"$bin" install >/dev/null 2>&1; cp bnpm-lock.json "$work/prune.lock"; mkdir node_modules/stray
"$bin" prune >/dev/null; [ ! -e node_modules/stray ] || fail "prune left a folder the lockfile does not list"; req . left-pad
"$bin" prune --prod >/dev/null; [ ! -e node_modules/left-pad ] || fail "prune --prod kept a devDependency"
ls node_modules/.bnpm | grep -q left-pad && fail "prune --prod kept the devDependency's package folder"; req . ms
cmp -s bnpm-lock.json "$work/prune.lock" || fail "prune --prod changed bnpm-lock.json"
rm -rf node_modules; "$bin" ci --prod >/dev/null; [ ! -e node_modules/left-pad ] || fail "ci --prod installed a devDependency"; req . ms
rm -rf node_modules; "$bin" install --prod >/dev/null 2>&1; cmp -s bnpm-lock.json "$work/prune.lock" || fail "install --prod rewrote bnpm-lock.json"
"$bin" install >/dev/null 2>&1; req . left-pad
echo '{"name":"prune","version":"1.0.0","dependencies":{"ms":"2.1.3","is-odd":"3.0.1"},"devDependencies":{"left-pad":"1.3.0"}}' > package.json
if "$bin" prune >/dev/null 2>&1; then fail "prune with a lockfile out of date should fail"; fi; ok

step "npm and pnpm flags: --force reinstalls, --include=dev wins over --omit, --shamefully-hoist, output flags"
cd "$work/prune"; echo '{"name":"prune","version":"1.0.0","dependencies":{"ms":"2.1.3"},"devDependencies":{"left-pad":"1.3.0"}}' > package.json
"$bin" install >/dev/null 2>&1; touch node_modules/.bnpm/ms@2.1.3/node_modules/ms/marker
"$bin" install --force >/dev/null 2>&1; [ ! -e node_modules/.bnpm/ms@2.1.3/node_modules/ms/marker ] || fail "--force did not reinstall"; req . ms
"$bin" install --omit=dev --include=dev >/dev/null 2>&1; req . left-pad
echo '{"name":"prune","version":"1.0.0","dependencies":{"is-odd":"3.0.1"}}' > package.json
"$bin" install --shamefully-hoist >/dev/null 2>&1; [ -e node_modules/is-number ] || fail "--shamefully-hoist did not hoist is-number"
"$bin" install >/dev/null 2>&1; [ ! -e node_modules/is-number ] || fail "a plain install kept the shamefully hoisted is-number"
"$bin" install --no-fund --no-audit --no-progress --no-color --foreground-scripts -q >/dev/null 2>&1 || fail "output-only flags should be accepted"
if "$bin" install --dry-run >/dev/null 2>&1; then fail "install --dry-run is not supported and should fail"; fi; ok

step "dedupe gives each range the highest locked version; --check reports without writing"
mkdir -p "$work/dedupe"; cd "$work/dedupe"
echo '{"name":"dd","version":"1.0.0","dependencies":{"ms":"2.1.2","debug":"4.1.1"}}' > package.json; "$bin" install >/dev/null 2>&1
echo '{"name":"dd","version":"1.0.0","dependencies":{"ms":"^2.1.1","debug":"4.1.1"}}' > package.json; "$bin" install >/dev/null 2>&1
[ "$(grep -c '"ms@2.1' bnpm-lock.json)" -ge 2 ] || fail "the setup should lock two copies of ms"
cp bnpm-lock.json "$work/dedupe.lock"
if "$bin" dedupe --check >/dev/null 2>&1; then fail "dedupe --check should fail when it would change the lockfile"; fi
cmp -s bnpm-lock.json "$work/dedupe.lock" || fail "dedupe --check wrote the lockfile"
"$bin" dedupe >/dev/null 2>&1; lacks bnpm-lock.json '"ms@2.1.2"'; [ "$(node -p "require('ms/package.json').version")" = 2.1.3 ] || fail "dedupe did not relink ms"
"$bin" dedupe --check >/dev/null 2>&1 || fail "dedupe --check should pass after dedupe"; ok

step "another package manager's lockfile: versions kept, misses warned, ci points to import"
mkdir -p "$work/imp"; cd "$work/imp"; echo '{"name":"imp","version":"1.0.0","dependencies":{"ms":"^2.0.0"}}' > package.json
echo '{"name":"imp","lockfileVersion":3,"packages":{"":{"name":"imp"},"node_modules/ms":{"version":"2.1.2","resolved":"https://registry.npmjs.org/ms/-/ms-2.1.2.tgz"}}}' > package-lock.json
if "$bin" ci >/dev/null 2> "$work/imp.err"; then fail "ci without bnpm-lock.json should fail"; fi; has "$work/imp.err" 'bnpm import'
"$bin" install > "$work/imp.out" 2>&1; has "$work/imp.out" 'Importing versions from package-lock.json'
[ "$(node -p "require('./node_modules/ms/package.json').version")" = 2.1.2 ] || fail "package-lock.json's ms@2.1.2 was not kept"
has bnpm-lock.json '"ms@2.1.2"'; [ -f package-lock.json ] || fail "the old lockfile was removed"
rm -rf node_modules bnpm-lock.json package-lock.json; printf "lockfileVersion: '9.0'\npackages:\n  ms@2.1.1:\n    resolution: {integrity: sha512-x}\n" > pnpm-lock.yaml
"$bin" import >/dev/null 2>&1; [ "$(node -p "require('./node_modules/ms/package.json').version")" = 2.1.1 ] || fail "pnpm-lock.yaml's ms@2.1.1 was not kept"
echo '{"name":"imp","version":"1.0.0","dependencies":{"ms":"^3.0.0-canary"}}' > package.json; rm -f bnpm-lock.json
"$bin" install > "$work/imp.out" 2>&1 || true; has "$work/imp.out" 'did not fit the ranges'; ok

step "packageManager and devEngines pins"
mkdir -p "$work/pins"; cd "$work/pins"
echo '{"name":"pins","packageManager":"pnpm@10.0.0","dependencies":{"ms":"2.1.3"}}' > package.json
"$bin" install > "$work/pins.out" 2>&1 || fail "another packageManager should only warn"; has "$work/pins.out" 'pins pnpm@10.0.0'
echo '{"name":"pins","packageManager":"bnpm@0.0.1","dependencies":{"ms":"2.1.3"}}' > package.json
"$bin" install > "$work/pins.out" 2>&1 || fail "an older bnpm pin should only warn (as before 0.4.0)"; has "$work/pins.out" 'pins bnpm@0.0.1'
echo '{"name":"pins","devEngines":{"packageManager":{"name":"bnpm","version":">=999","onFail":"error"}},"dependencies":{"ms":"2.1.3"}}' > package.json
if "$bin" install >/dev/null 2>&1; then fail "devEngines onFail error should stop the install"; fi; ok

step "allow-git=none refuses a git dependency"
mkdir -p "$work/nogit"; cd "$work/nogit"; echo '{"name":"nogit","dependencies":{"is-number":"github:jonschlinkert/is-number#7.0.0"}}' > package.json
printf 'allow-git=none\n' > .npmrc
if "$bin" install > "$work/nogit.out" 2>&1; then fail "allow-git=none should refuse a git dependency"; fi; has "$work/nogit.out" 'allow-git=none'; ok

step "--lockfile-only, add --no-save, --network-concurrency"
mkdir -p "$work/lfo"; cd "$work/lfo"; echo '{"name":"lfo","version":"1.0.0","dependencies":{"ms":"2.1.3"}}' > package.json
"$bin" install --lockfile-only >/dev/null; [ -f bnpm-lock.json ] && [ ! -e node_modules ] || fail "--lockfile-only should write only the lockfile"
"$bin" install --network-concurrency=4 >/dev/null; req . ms
cp package.json "$work/lfo.pj"; cp bnpm-lock.json "$work/lfo.lock"
"$bin" add left-pad@1.3.0 --no-save >/dev/null 2>&1; req . left-pad
cmp -s package.json "$work/lfo.pj" && cmp -s bnpm-lock.json "$work/lfo.lock" || fail "--no-save changed package.json or the lockfile"; ok
step ".npmrc proxy, noproxy, cafile and ignored settings"
mkdir -p "$work/net"; cd "$work/net"; echo '{"name":"net","dependencies":{"left-pad":"1.3.0"}}' > package.json
printf 'https-proxy=http://127.0.0.1:9\n' > .npmrc
if BNPM_STORE="$work/net-store" "$bin" install >/dev/null 2>&1; then fail "a dead https-proxy should make the install fail"; fi
printf 'https-proxy=http://127.0.0.1:9\nnoproxy=registry.npmjs.org\n' > .npmrc
BNPM_STORE="$work/net-store" "$bin" install >/dev/null 2>&1 || fail "noproxy should bypass the proxy"
printf 'cafile=/nonexistent/ca.pem\n' > .npmrc; rm -rf node_modules; if "$bin" install --frozen-lockfile >/dev/null 2>&1; then fail "a missing cafile should be an error"; fi
printf 'strict-ssl=false\n' > .npmrc; rm -rf node_modules
"$bin" install > "$work/net.out" 2>&1 || fail "a global strict-ssl=false should only warn (as before 0.4.0)"; has "$work/net.out" ':strict-ssl=false'; ok

step "global installs: add -g, list -g, remove -g, setup"
mkdir -p "$work/gl"; cd "$work/gl"; export BNPM_HOME="$work/gl-home"
"$bin" add -g semver@7.6.0 >/dev/null; [ "$("$BNPM_HOME/bin/semver" 1.2.3)" = 1.2.3 ] || fail "global semver command"
"$bin" list -g | grep -q '^semver@7.6.0' || fail "list -g"; [ ! -e package.json ] || fail "add -g touched the current folder"
"$bin" remove -g semver >/dev/null; [ ! -e "$BNPM_HOME/bin/semver" ] || fail "remove -g left the command"
HOME="$work/gl" SHELL=/bin/zsh "$bin" setup >/dev/null; grep -q "$BNPM_HOME/bin" "$work/gl/.zshrc" || fail "setup did not add the PATH line"
unset BNPM_HOME; ok

step "file: folders are installed with their own dependencies; link: stays a symlink"
mkdir -p "$work/inj/lib" "$work/inj/app" "$work/inj/ln"; cd "$work/inj"
echo '{"name":"lib","version":"1.0.0","main":"index.js","dependencies":{"ms":"2.1.3"}}' > lib/package.json
echo "module.exports = () => require('ms')(1000) + ' v1'" > lib/index.js
echo '{"name":"ln","version":"1.0.0"}' > ln/package.json; echo "module.exports = 'ln'" > ln/index.js
echo '{"name":"app","version":"1.0.0","dependencies":{"lib":"file:../lib","ln":"link:../ln"}}' > app/package.json
cd app; "$bin" install >/dev/null
[ "$(node -p "require('lib')()")" = "1s v1" ] || fail "file: folder cannot load its own dependency"
[ -L node_modules/ln ] || fail "link: should stay a symlink"; has bnpm-lock.json '"source": "file:../lib"'
echo "module.exports = () => require('ms')(1000) + ' v2'" > ../lib/index.js; "$bin" install >/dev/null
[ "$(node -p "require('lib')()")" = "1s v2" ] || fail "an edited file: folder was not packed again"; ok

step "peer settings: auto-install-peers, legacy-peer-deps, strict-peer-dependencies"
mkdir -p "$work/peers"; cd "$work/peers"; echo '{"name":"peers","dependencies":{"react-dom":"18.3.1"}}' > package.json
has_react() { grep -q '"react@18.3.1"' bnpm-lock.json; }
"$bin" install >/dev/null 2>&1; has_react || fail "react should be auto-installed by default"
printf 'auto-install-peers=false\n' > .npmrc; "$bin" install > "$work/peers.out" 2>&1
! has_react || fail "auto-install-peers=false kept react"; has "$work/peers.out" 'missing its peer react'
printf 'legacy-peer-deps=true\n' > .npmrc; "$bin" install > "$work/peers.out" 2>&1; lacks "$work/peers.out" 'peer'
rm .npmrc; "$bin" install >/dev/null 2>&1; has_react || fail "react not installed again after turning auto-install back on"
echo '{"name":"peers","dependencies":{"react":"17.0.2","react-dom":"18.3.1"}}' > package.json; printf 'strict-peer-dependencies=true\n' > .npmrc
if "$bin" install > "$work/peers.out" 2>&1; then fail "strict-peer-dependencies should fail on a wrong peer version"; fi; has "$work/peers.out" 'strict-peer-dependencies'; ok

step "public-hoist-pattern and shamefully-hoist"
mkdir -p "$work/hp"; cd "$work/hp"; echo '{"name":"hp","dependencies":{"react":"18.3.1","react-dom":"18.3.1"}}' > package.json
"$bin" install >/dev/null 2>&1; [ ! -e node_modules/scheduler ] || fail "nothing should be hoisted by default"
printf 'public-hoist-pattern=scheduler\n' > .npmrc; "$bin" install >/dev/null 2>&1; req . scheduler; [ ! -e node_modules/js-tokens ] || fail "only the pattern should be hoisted"
printf 'shamefully-hoist=true\n' > .npmrc; "$bin" install >/dev/null 2>&1; req . js-tokens
rm .npmrc; "$bin" install >/dev/null 2>&1; [ ! -e node_modules/scheduler ] || fail "hoisted links should go when the setting does"; ok

step "overrides with catalog: values"
mkdir -p "$work/catov"; cd "$work/catov"; printf 'packages:\n  - "."\ncatalog:\n  ms: 2.1.1\n' > pnpm-workspace.yaml
echo '{"name":"catov","dependencies":{"debug":"4.3.4"},"pnpm":{"overrides":{"ms":"catalog:"}}}' > package.json
"$bin" install >/dev/null 2>&1; has bnpm-lock.json '"ms@2.1.1"'; lacks bnpm-lock.json '"ms@2.1.2"'; ok

step "dependenciesMeta.optional skips a direct dependency built for another platform"
mkdir -p "$work/metaopt"; cd "$work/metaopt"
echo '{"name":"metaopt","devDependencies":{"@esbuild/win32-x64":"0.20.0"},"dependenciesMeta":{"@esbuild/win32-x64":{"optional":true}}}' > package.json
"$bin" install > "$work/metaopt.out" 2>&1 || fail "install should succeed"; lacks "$work/metaopt.out" 'not built for'
[ ! -e node_modules/@esbuild/win32-x64 ] || fail "the other platform's package was installed"; has bnpm-lock.json '"@esbuild/win32-x64@0.20.0"'
echo '{"name":"metaopt","devDependencies":{"@esbuild/win32-x64":"99.0.0"},"dependenciesMeta":{"@esbuild/win32-x64":{"optional":true}}}' > package.json
if "$bin" install >/dev/null 2>&1; then fail "an unresolvable version should still fail"; fi; ok

step "two installs at once share an empty store safely"
cw="$work/concurrent"; mkdir -p "$cw/a" "$cw/b"
for d in a b; do echo '{"name":"c-'$d'","dependencies":{"react":"18.3.1","react-dom":"18.3.1","semver":"7.6.0","ms":"2.1.3"}}' > "$cw/$d/package.json"; done
ra=0; rb=0
(cd "$cw/a" && BNPM_STORE="$work/shared-store" "$bin" install >"$work/conc-a.out" 2>&1) & pa=$!
(cd "$cw/b" && BNPM_STORE="$work/shared-store" "$bin" install --global-store >"$work/conc-b.out" 2>&1) & pb=$!
wait $pa || ra=$?; wait $pb || rb=$?
[ $ra = 0 ] && [ $rb = 0 ] || fail "a concurrent install failed: $(cat "$work/conc-a.out" "$work/conc-b.out" | grep -v '^warn' | tail -3)"
for d in a b; do (cd "$cw/$d" && node -e "require('react-dom/package.json'); if (require('semver').valid('1.2.3') !== '1.2.3') process.exit(1)") || fail "project $d is incomplete after a concurrent install"; done
cd "$work"; ok

step "a stalled download is hedged on a fresh connection instead of waited out"
if command -v python3 >/dev/null 2>&1; then
  sp=$(( 20000 + $$ % 20000 )); mkdir -p "$work/stall"; cd "$work/stall"
  echo '{"name":"stall","dependencies":{"semver":"7.6.0","ms":"2.1.3"}}' > package.json
  python3 -I "$here/stall-registry.py" "$sp" 5 /semver/-/ >/dev/null 2>&1 & srv=$!; sleep 1
  rc=0; t0=$(date +%s); BNPM_STORE="$work/stall-store" "$bin" install --registry "http://127.0.0.1:$sp/" >/dev/null 2>&1 || rc=$?; t1=$(date +%s)
  kill $srv 2>/dev/null || true; wait $srv 2>/dev/null || true
  [ $rc = 0 ] || fail "install through the stalling registry failed"; req . semver
  [ $((t1 - t0)) -lt 4 ] || fail "a 5 s stall still delayed the install by $((t1 - t0)) s"; ok
else
  echo "skipped (no python3)"
fi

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
"$bin" install >/dev/null 2>&1; [ ! -e bnpm-lock.json ] || fail "package-lock=false wrote node_modules' copy of the lockfile"
ls node_modules/.bnpm | grep -q '^left-pad@1.3.0$' || fail "packageExtensions did not add left-pad"; ok

# --- a workspace ------------------------------------------------------------------------
w="$work/ws"; mkdir -p "$w/apps/web" "$w/apps/api"; cd "$w"
echo '{"name":"ws","private":true,"workspaces":["apps/*"]}' > package.json
echo '{"name":"web","version":"1.0.0","dependencies":{"ms":"^2"}}' > apps/web/package.json
echo '{"name":"api","version":"1.0.0"}' > apps/api/package.json
"$bin" install >/dev/null

step "a member's commands are linked for the members that depend on it"
echo '{"name":"api","version":"1.0.0","bin":{"api-cli":"cli.js"}}' > apps/api/package.json
printf '#!/usr/bin/env node\nconsole.log("api ok")\n' > apps/api/cli.js
echo '{"name":"web","version":"1.0.0","dependencies":{"ms":"^2","api":"workspace:*"}}' > apps/web/package.json
"$bin" install >/dev/null; [ "$(cd apps/web && ./node_modules/.bin/api-cli)" = "api ok" ] || fail "api-cli not linked in web"; ok

step "members' links are relative, so the workspace can move"
case "$(readlink apps/web/node_modules/ms)" in /*) fail "absolute link in a member" ;; esac
mv "$w" "$work/ws-moved"; req "$work/ws-moved/apps/web" ms; mv "$work/ws-moved" "$w"; cd "$w"; ok

step "a workspace reinstall with nothing changed is a no-op; a removed member link is restored"
"$bin" install > "$work/ws-noop.out" 2>&1; has "$work/ws-noop.out" "Already up to date"
rm apps/web/node_modules/api; "$bin" install > "$work/ws-repair.out" 2>&1
if grep -q "Already up to date" "$work/ws-repair.out"; then fail "a missing member link was not noticed"; fi
[ "$(cd apps/web && ./node_modules/.bin/api-cli)" = "api ok" ] && [ -L apps/web/node_modules/api ] || fail "the member link was not restored"; ok

step "--filter add edits only the member"
"$bin" --filter web add picocolors@1 >/dev/null
has apps/web/package.json picocolors; lacks package.json picocolors; lacks apps/api/package.json picocolors; ok

step "--filter that matches nothing is an error"
if "$bin" --filter nope add ms >/dev/null 2>&1; then fail "expected an error"; fi; lacks package.json '"ms"'; ok

step "--filter remove"
"$bin" --filter web remove picocolors >/dev/null; lacks apps/web/package.json picocolors; ok

step "members with different peers get their own copies (react 17 and 18)"
pw="$work/peerws"; mkdir -p "$pw/apps/a" "$pw/apps/b"; cd "$pw"
echo '{"name":"pw","private":true,"workspaces":["apps/*"]}' > package.json
echo '{"name":"a","version":"1.0.0","dependencies":{"react":"18.3.1","use-sync-external-store":"1.2.0"}}' > apps/a/package.json
echo '{"name":"b","version":"1.0.0","dependencies":{"react":"17.0.2","use-sync-external-store":"1.2.0"}}' > apps/b/package.json
peer_react() { (cd "apps/$1" && node -p "const p=require.resolve('use-sync-external-store'); require(require.resolve('react/package.json',{paths:[p]})).version"); }
"$bin" install >/dev/null; [ "$(peer_react a)" = 18.3.1 ] && [ "$(peer_react b)" = 17.0.2 ] || fail "a member got the other member's react"
has bnpm-lock.json '"lockfileVersion": 1'; has bnpm-lock.json 'use-sync-external-store@1.2.0(react@17.0.2)'
links() { find node_modules apps/a/node_modules apps/b/node_modules -type l 2>/dev/null | sort | while read -r l; do printf '%s -> %s\n' "$l" "$(readlink "$l")"; done; }
links > "$work/peerws.fresh"; cp bnpm-lock.json "$work/peerws.lock"
rm -rf node_modules apps/*/node_modules; "$bin" ci >/dev/null; [ "$(peer_react b)" = 17.0.2 ] || fail "ci lost the peer variant"
links > "$work/peerws.ci"; cmp -s "$work/peerws.fresh" "$work/peerws.ci" || fail "ci linked differently from the install that wrote the lockfile"
"$bin" install >/dev/null; cmp -s bnpm-lock.json "$work/peerws.lock" || fail "a reinstall rewrote an up-to-date lockfile"
cd "$w"; ok

step "hoisted layout: members' dependencies, nested on conflict, members' commands"
hw="$work/hoistws"; mkdir -p "$hw/apps/a" "$hw/apps/b"; cd "$hw"
echo '{"name":"hw","private":true,"workspaces":["apps/*"],"dependencies":{"ms":"2.1.3"}}' > package.json
echo '{"name":"a","version":"1.0.0","dependencies":{"ms":"2.0.0","semver":"7.6.0"}}' > apps/a/package.json
echo '{"name":"b","version":"1.0.0","dependencies":{"left-pad":"1.3.0","a":"workspace:*"}}' > apps/b/package.json
"$bin" install --linker hoisted >/dev/null
[ "$(node -p "require('ms/package.json').version")" = 2.1.3 ] || fail "root lost its ms"
[ "$(cd apps/a && node -p "require('ms/package.json').version")" = 2.0.0 ] || fail "member a did not get its own ms"
req apps/b left-pad; (cd apps/b && node -e "require.resolve('a/package.json')") || fail "member b cannot resolve member a"; [ "$(cd apps/a && ./node_modules/.bin/semver 1.2.3)" = 1.2.3 ] || fail "member command not linked"
cd "$w"; ok

step "dependenciesMeta.injected: each app gets its own copy of a shared member, with its own peers"
iw="$work/injws"; mkdir -p "$iw/packages/ui" "$iw/packages/utils" "$iw/apps/web" "$iw/apps/legacy"; cd "$iw"
echo '{"name":"iw","private":true,"workspaces":["apps/*","packages/*"]}' > package.json
echo '{"name":"utils","version":"1.0.0","main":"i.js","dependencies":{"ms":"2.1.3"}}' > packages/utils/package.json; echo "module.exports=()=>require('ms')(1000)" > packages/utils/i.js
echo '{"name":"ui","version":"1.0.0","main":"i.js","peerDependencies":{"react":"^17.0.0 || ^18.0.0"},"dependencies":{"utils":"workspace:*"}}' > packages/ui/package.json
echo "module.exports=()=>require('react/package.json').version+' '+require('utils')()" > packages/ui/i.js
echo '{"name":"web","version":"1.0.0","dependencies":{"react":"18.3.1","ui":"workspace:*"},"dependenciesMeta":{"ui":{"injected":true}}}' > apps/web/package.json
echo '{"name":"legacy","version":"1.0.0","dependencies":{"react":"17.0.2","ui":"workspace:*"},"dependenciesMeta":{"ui":{"injected":true}}}' > apps/legacy/package.json
"$bin" install >/dev/null
[ "$(cd apps/web && node -p "require('ui')()")" = "18.3.1 1s" ] || fail "web's injected ui should see react 18 and load utils"
[ "$(cd apps/legacy && node -p "require('ui')()")" = "17.0.2 1s" ] || fail "legacy's injected ui should see react 17"
cd "$w"; ok

step "add inside a member keeps one lockfile"
(cd apps/api && "$bin" add ms@2.1.3 >/dev/null)
has apps/api/package.json '"ms"'; [ ! -e apps/api/bnpm-lock.json ] || fail "second lockfile in apps/api"
rm -rf node_modules apps/*/node_modules; "$bin" ci >/dev/null; req apps/api ms; ok

step "pack resolves workspace: and catalog: specs and runs prepack"
cd "$w"
printf 'catalog:\n  ms: 2.1.3\n' > pnpm-workspace.yaml
echo '{"name":"lib","version":"1.0.0","scripts":{"prepack":"echo built > built.txt"},"files":["built.txt"],"dependencies":{"web":"workspace:^","ms":"catalog:"}}' > apps/lib.json
mkdir -p apps/lib && mv apps/lib.json apps/lib/package.json
(cd apps/lib && "$bin" pack >/dev/null)
tar -xzOf apps/lib/lib-1.0.0.tgz package/package.json > "$work/packed.json"
has "$work/packed.json" '"web":"^1.0.0"'; has "$work/packed.json" '"ms":"2.1.3"'; lacks "$work/packed.json" 'workspace:'
tar -tzf apps/lib/lib-1.0.0.tgz | grep -q package/built.txt || fail "prepack output not packed"
echo '{"name":"bad","version":"1.0.0","dependencies":{"nope":"workspace:*"}}' > apps/lib/package.json
if (cd apps/lib && "$bin" pack >/dev/null 2>&1); then fail "an unknown workspace member should fail"; fi; ok

# --- project commands (#55) -------------------------------------------------------------
step "version bumps, runs its scripts, commits and tags; refuses a dirty tree"
v="$work/version"; mkdir -p "$v"; cd "$v"
printf '{\n  "name": "v",\n  "version": "1.2.3",\n  "scripts": {\n    "preversion": "echo pre > pre.txt",\n    "postversion": "echo post > post.txt"\n  }\n}\n' > package.json
export GIT_AUTHOR_NAME=t GIT_AUTHOR_EMAIL=t@example.com GIT_COMMITTER_NAME=t GIT_COMMITTER_EMAIL=t@example.com
git init -q; printf 'pre.txt\npost.txt\n' > .gitignore; git add -A; git commit -qm init
[ "$("$bin" version patch | tail -1)" = v1.2.4 ] || fail "version patch did not print v1.2.4"
has package.json '"version": "1.2.4"'; [ -f pre.txt ] && [ -f post.txt ] || fail "pre/postversion did not run"
[ "$(git tag)" = v1.2.4 ] || fail "no v1.2.4 tag"; [ "$(git log -1 --format=%s)" = 1.2.4 ] || fail "no 1.2.4 commit"
echo x > dirty.txt; git add dirty.txt
if "$bin" version minor >/dev/null 2>&1; then fail "version should refuse uncommitted changes"; fi; has package.json '"version": "1.2.4"'
git reset -q dirty.txt; rm dirty.txt
"$bin" version prerelease --preid beta --no-git-tag-version >/dev/null; has package.json '"version": "1.2.5-beta.0"'
[ "$(git tag)" = v1.2.4 ] || fail "--no-git-tag-version made a tag"; ok

step "pkg get, set and delete; config set, get and delete in a user .npmrc"
"$bin" pkg set scripts.build=tsc publishConfig.access=public >/dev/null; "$bin" pkg set private=true --json >/dev/null
[ "$("$bin" pkg get scripts.build)" = '"tsc"' ] || fail "pkg get scripts.build"
has package.json '"access": "public"'; has package.json '"private": true'
"$bin" pkg delete scripts.preversion; lacks package.json preversion
h="$work/home"; mkdir -p "$h"
HOME="$h" "$bin" config set save-exact true; HOME="$h" "$bin" config set //registry.example/:_authToken=secret
[ "$(HOME="$h" "$bin" config get save-exact)" = true ] || fail "config get save-exact"
[ "$(HOME="$h" "$bin" config get //registry.example/:_authToken)" = "(protected)" ] || fail "config get printed a token"
HOME="$h" "$bin" config list | grep -q secret && fail "config list printed a token"
[ "$(ls -l "$h/.npmrc" | cut -c1-10)" = "-rw-------" ] || fail ".npmrc with a token is readable by others"
HOME="$h" "$bin" config delete save-exact; lacks "$h/.npmrc" save-exact
HOME="$h" "$bin" config set fund false --location project; has .npmrc 'fund=false'; ok

step "t runs the test script, help <command>, create runs create-<name>"
"$bin" pkg set 'scripts.test=echo tested' >/dev/null; [ "$("$bin" t | tail -1)" = tested ] || fail "bnpm t"
"$bin" help prune | grep -q 'bnpm prune' || fail "help prune"
if "$bin" help no-such-command >/dev/null 2>&1; then fail "help for an unknown command should fail"; fi
(cd "$work" && "$bin" create vite@5.5.5 created --template vanilla >/dev/null 2>&1); [ -f "$work/created/package.json" ] || fail "create vite made no project"; ok

step "unlink removes a bnpm link and restores the registry version"
mkdir -p "$work/ul/lib" "$work/ul/app"; cd "$work/ul/lib"; echo '{"name":"ms","version":"9.9.9"}' > package.json; "$bin" link >/dev/null
cd "$work/ul/app"; echo '{"name":"app","version":"1.0.0","dependencies":{"ms":"2.1.3"}}' > package.json; "$bin" install >/dev/null
"$bin" link ms >/dev/null; [ "$(node -p "require('ms/package.json').version")" = 9.9.9 ] || fail "link ms"
"$bin" unlink ms >/dev/null; [ "$(node -p "require('ms/package.json').version")" = 2.1.3 ] || fail "unlink ms did not restore 2.1.3"
if "$bin" unlink ms >/dev/null 2>&1; then fail "unlink of a package that is not linked should fail"; fi
(cd "$work/ul/lib" && "$bin" unlink >/dev/null) || fail "unlink in the linked package"; ok

step "view, info, search, whoami and audit against the registry"
cd "$work/single"
[ "$("$bin" view ms@2.1.3 version)" = 2.1.3 ] || fail "view ms@2.1.3 version"
[ "$("$bin" info ms@^2.1.0 dist.tarball)" = https://registry.npmjs.org/ms/-/ms-2.1.3.tgz ] || fail "info dist.tarball"
"$bin" view ms versions | grep -q '"2.1.3"' || fail "view versions"
"$bin" search left-pad | grep -q left-pad || fail "search"
if HOME="$work/nologin" "$bin" whoami >/dev/null 2>&1; then fail "whoami without a login should fail"; fi
rc=0; "$bin" audit >/dev/null 2>&1 || rc=$?; [ $rc -le 1 ] || fail "audit crashed (exit $rc)"; ok

echo "e2e: $pass checks passed"
