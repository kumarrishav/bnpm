#!/bin/bash
# Runs a share of the vltpkg/benchmarks matrix, uploading each (fixture, variation) as it finishes.
# Usage: vlt-run.sh <machine-name> "<fixtures>" "<variations>" [run]
export HOME=/root PATH=/opt/node/bin:/root/.blood/bin:/usr/local/bin:/usr/bin:/bin
OUT=s3://<your-results-bucket>/out/vlt2
NAME=$1 FIXTURES=$2 VARIATIONS=$3 RUNFIX=${4:-}
LOG=/bench/run-$NAME.log
cd /bench/vltbench
# the workflow's tool list, plus bnpm
export BENCH_INCLUDE=${BENCH_INCLUDE_OVERRIDE:-npm,yarn,berry,zpm,pnpm,vlt,bun,deno,aube,upm,bnpm,bnpmgvs,nx,turbo,vp,node}
# the Yarn 6 version vlt's workflow pins
export BENCH_ZPM_VERSION=6.0.0-rc.20
upload() { tar -czf /tmp/up.tgz -C suite/results "$1" 2>/dev/null && aws s3 cp --quiet /tmp/up.tgz "$OUT/$2.tgz"; }
for f in $FIXTURES; do
  for v in $VARIATIONS; do
    # the workflow's tuning: heavy fixtures get warmup 1 / runs 3, the rest 2 / 5
    w=2 r=5; case $f in large|babylon) w=1 r=3;; esac
    echo "=== $(date -u +%H:%M:%S) start $f $v (warmup $w runs $r)" >> $LOG
    BENCH_WARMUP=$w BENCH_RUNS=$r ./suite/bench run --fixtures=$f --variation=$v >> /bench/detail-$NAME.log 2>&1 || echo "!!! failed $f $v" >> $LOG
    upload "$f/$v" "$f--$v${RESULT_TAG:-}"
    aws s3 cp --quiet $LOG "$OUT/log-$NAME.txt" || true
    echo "=== $(date -u +%H:%M:%S) done $f $v" >> $LOG
  done
done
if [ -n "$RUNFIX" ]; then
  echo "=== $(date -u +%H:%M:%S) start run" >> $LOG
  BENCH_INCLUDE=npm,yarn,berry,zpm,pnpm,vlt,bun,deno,aube,upm,bnpm,bnpmgvs,nx,turbo,node BENCH_WARMUP=2 BENCH_RUNS=5 ./suite/bench run --fixtures=run --variation=run >> /bench/detail-$NAME.log 2>&1 || echo "!!! failed run" >> $LOG
  upload "run/run" "run--run"
fi
aws s3 cp --quiet /bench/versions.json "$OUT/versions-$NAME.json" || true
aws s3 cp --quiet /bench/machine.txt "$OUT/machine-$NAME.txt" || true
gzip -c /bench/detail-$NAME.log > /tmp/d.gz && aws s3 cp --quiet /tmp/d.gz "$OUT/detail-$NAME.log.gz"
echo "ALL DONE $(date -u +%H:%M:%S)" >> $LOG
aws s3 cp --quiet $LOG "$OUT/log-$NAME.txt" || true
