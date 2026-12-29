#!/bin/bash
# Size of each package manager itself: installed the way vltpkg/benchmarks installs it
# (npm install -g into its own folder; bnpm from its release archive), then measured for
# bytes on disk, whether it needs Node.js to run, and `--version` start-up time.
# Run on a clean Ubuntu 24.04 (for example: docker run --rm -v "$PWD/bench:/bench" ubuntu:24.04
# bash /bench/size.sh). Prints a Markdown table and writes /bench/results/size.json.
set -euo pipefail
export DEBIAN_FRONTEND=noninteractive
apt-get update -qq >/dev/null
apt-get install -y -qq curl ca-certificates xz-utils unzip file hyperfine jq libcurl4 libatomic1 >/dev/null

BNPM=${BNPM:-0.3.3}; NODE_MAJOR=${NODE_MAJOR:-26}
BUN=${BUN:-1.5.0}; DENO=${DENO:-2.9.10}; AUBE=${AUBE:-2.14.0}; PNPM=${PNPM:-12.31.0}
VLT=${VLT:-1.10.1}; NPM=${NPM:-12.2.3}; YARN1=${YARN1:-1.22.22}; YARN4=${YARN4:-4.19.0}
case "$(uname -m)" in x86_64) arch=x64 ;; aarch64) arch=arm64 ;; esac

# Node.js, as the benchmark machines have it (the JS-based tools need it to run)
tgz=$(curl -fsSL "https://nodejs.org/dist/latest-v$NODE_MAJOR.x/" | grep -o "node-v$NODE_MAJOR[0-9.]*-linux-$arch.tar.xz" | head -1)
curl -fsSL "https://nodejs.org/dist/latest-v$NODE_MAJOR.x/$tgz" | tar -xJ -C /opt
mv "/opt/${tgz%.tar.xz}" /opt/node
export PATH=/opt/node/bin:$PATH
npm install -g -s "npm@$NPM" >/dev/null
node_ver=$(node -v)

T=/tools; mkdir -p $T
rows=()
bytes() { du -sb "$1" | cut -f1; }
mb() { awk -v b="$1" 'BEGIN { printf "%.1f MB", b / 1000000 }'; }
# needs Node.js when the command it runs is a script for node
needs_node() { head -c 64 "$(readlink -f "$1")" | grep -q 'node' && echo yes || echo no; }
startup() { # mean of 30 runs, in ms with one decimal
  hyperfine -N --warmup 3 --runs 30 --export-json /tmp/h.json "$1 --version" >/tmp/h.log 2>&1 || { cat /tmp/h.log >&2; exit 1; }
  jq '.results[0].mean * 10000 | round / 10' /tmp/h.json
}
add() { # name version dir bin
  local b; b=$(bytes "$3")
  rows+=("$1|$2|$b|$(needs_node "$4")|$(startup "$4")")
}
npm_tool() { # name version spec bin [allow-scripts]
  local d="$T/$(echo "$1" | tr -c 'A-Za-z0-9\n' '_')"; mkdir -p "$d"
  npm install -g -s --prefix "$d" ${5:+--allow-scripts=$5} "$3" >/dev/null
  add "$1" "$2" "$d" "$d/bin/$4"
}

# bnpm: the release archive, as install.sh installs it
mkdir -p $T/bnpm && curl -fsSL "https://github.com/kumarrishav/bnpm/releases/download/v$BNPM/bnpm-linux-$arch.tar.gz" | tar -xz -C $T/bnpm bnpm
add bnpm "$BNPM" $T/bnpm/bnpm $T/bnpm/bnpm
npm_tool Bun "$BUN" "bun@$BUN" bun bun
npm_tool Deno "$DENO" "deno@$DENO" deno deno
npm_tool Aube "$AUBE" "@endevco/aube@$AUBE" aube @endevco/aube
npm_tool pnpm "$PNPM" "pnpm@$PNPM" pnpm pnpm
npm_tool vlt "$VLT" "vlt@$VLT" vlt
add npm "$NPM" /opt/node/lib/node_modules/npm /opt/node/bin/npm
npm_tool "Yarn 1" "$YARN1" "yarn@$YARN1" yarn
# Yarn 4 through Corepack, as the benchmark does: Corepack plus the Yarn it downloads
mkdir -p $T/yarn4/home && npm install -g -s --prefix $T/yarn4 corepack@latest >/dev/null
export COREPACK_HOME=$T/yarn4/home COREPACK_ENABLE_DOWNLOAD_PROMPT=0
printf '#!/bin/sh\nexec %s yarn@%s "$@"\n' "$T/yarn4/bin/corepack" "$YARN4" > $T/yarn4/yarn && chmod +x $T/yarn4/yarn
$T/yarn4/yarn --version >/dev/null
rows+=("Yarn 4|$YARN4|$(bytes $T/yarn4)|yes|$(startup $T/yarn4/yarn)")

node_bytes=$(bytes /opt/node)
echo "Measured on $(uname -m) Linux ($(. /etc/os-release; echo "$PRETTY_NAME")), Node.js $node_ver ($(mb "$node_bytes") on disk, needed by the tools marked yes)."
echo
echo "| Tool | Version | On disk | Needs Node.js | \`--version\` |"
echo "|---|---|---|---|---|"
json="["
for r in "${rows[@]}"; do
  IFS='|' read -r n v b nn ms <<< "$r"
  echo "| $n | $v | $(mb "$b") | $nn | $ms ms |"
  json+="{\"tool\":\"$n\",\"version\":\"$v\",\"bytes\":$b,\"needs_node\":\"$nn\",\"version_ms\":$ms},"
done
json="${json%,}]"
mkdir -p /bench/results
echo "{\"arch\":\"$(uname -m)\",\"node\":\"$node_ver\",\"node_bytes\":$node_bytes,\"tools\":$json}" | jq . > /bench/results/size.json
