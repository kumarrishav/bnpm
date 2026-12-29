#!/bin/bash
# Run 2: pulls every result set and builds one tree in vltpkg/benchmarks' layout. For each
# (fixture, scenario) the machine assigned to it is used; a helper's result (file name ending
# --mN) only where the assigned machine produced none (helpers ran the same commit and tools).
# Usage: vltmerge2.sh <work dir>
set -e
W=$1; mkdir -p $W/s3 $W/main
export AWS_REGION=us-east-2
aws s3 sync --quiet s3://<your-results-bucket>/out/vlt2/ $W/s3/
for t in $W/s3/*--*.tgz; do
  case $(basename $t .tgz) in *--m[0-9]*) ;; *) tar -xzf $t -C $W/main ;; esac
done
for t in $W/s3/*--m[0-9]*.tgz; do
  [ -e "$t" ] || continue
  b=$(basename $t .tgz); f=${b%%--*}; rest=${b#*--}; v=${rest%--*}
  if [ ! -s "$W/main/$f/$v/benchmarks.json" ]; then tar -xzf $t -C $W/main; echo "from ${rest##*--}: $f $v"; fi
done
find $W/main -name benchmarks.json | wc -l | sed 's/^/result sets: /'
