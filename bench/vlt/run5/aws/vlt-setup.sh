#!/bin/bash
# Prepares one benchmark machine (Ubuntu 24.04 x86-64) to run vltpkg/benchmarks with bnpm added.
# Usage: vlt-setup.sh <patch-url>   (runs as root from user-data)
exec >> /var/log/vlt-setup.log 2>&1
set -ex
export HOME=/root DEBIAN_FRONTEND=noninteractive
apt-get -o DPkg::Lock::Timeout=600 update -q
apt-get -o DPkg::Lock::Timeout=600 install -y -q clang lld libcurl4-openssl-dev libssl-dev zlib1g-dev git rsync jq strace unzip wget curl ca-certificates xz-utils perl time
# Node 26, as the benchmark workflow uses
NODE=$(curl -fsSL https://nodejs.org/dist/latest-v26.x/ | grep -o 'node-v26[0-9.]*-linux-x64.tar.xz' | head -1)
curl -fsSL "https://nodejs.org/dist/latest-v26.x/$NODE" | tar -xJ -C /opt
mv /opt/${NODE%.tar.xz} /opt/node   # a real directory: setup.sh compares pnpm's path with npm prefix -g
export PATH=/opt/node/bin:/root/.blood/bin:/usr/local/bin:/usr/bin:/bin
# AWS CLI, to upload results
command -v aws >/dev/null || { curl -fsSL https://awscli.amazonaws.com/awscli-exe-linux-x86_64.zip -o /tmp/aws2.zip && unzip -q /tmp/aws2.zip -d /tmp/aws2 && /tmp/aws2/aws/install; }
# bnpm from source, at the pushed commit
curl -fsSL https://raw.githubusercontent.com/anomalyco/blood/v0.0.30/tools/install/install.sh | BLOOD_VERSION=0.0.30 sh
git clone -q https://github.com/kumarrishav/bnpm /src/bnpm
cd /src/bnpm && git checkout -q ${BNPM_REF:-v0.4.4} && blood pkg fetch && blood build bnpm.main -o /usr/local/bin/bnpm
bnpm --version
# vltpkg/benchmarks at a fixed commit, plus bnpm
git clone -q https://github.com/vltpkg/benchmarks /bench/vltbench
cd /bench/vltbench && git checkout -q 23314b3c28e5b9509a59b5b3542dfb77279dd60f
case "$1" in http*) curl -fsSL "$1" -o /bench/add-bnpm.pl ;; esac
perl /bench/add-bnpm.pl suite
# the suite's own setup: hyperfine 1.19, jq, strace, every package manager @latest
cd /bench/vltbench/suite && bash ./scripts/setup.sh
cp results/versions.json /bench/versions.json || true
{ uname -a; nproc; free -g; df -h /; node -v; bnpm --version; } > /bench/machine.txt 2>&1
touch /bench/READY
