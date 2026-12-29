#!/bin/bash
# Pulls every result set from S3 and builds two trees in vltpkg/benchmarks' layout:
#   main/   the main run (bnpm c44f8b4, all 11 tools): for each (fixture, scenario) the original
#           machine's result, else a Babylon helper's (m11, m12, m13: same commit, same tools)
#   after/  bnpm 54244c3 (both fixes) with calibration tools: Babylon from m9, node_modules from m10
# Usage: vltmerge.sh <work dir>
set -e
W=$1; mkdir -p $W/s3 $W/main $W/after
export AWS_REGION=us-east-2
aws s3 sync --quiet s3://<your-results-bucket>/out/vlt/ $W/s3/
x() { mkdir -p "$2" && tar -xzf "$1" -C "$2"; }
for t in $W/s3/*--*.tgz; do
  b=$(basename $t .tgz)
  case $b in
    *--m9|*--m10) x $t $W/after ;;
    *--m11|*--m12|*--m13) ;;                     # helpers: second pass below
    *) x $t $W/main ;;
  esac
done
# helpers fill only what the original machine did not produce (or produced without results)
for t in $W/s3/*--m1[123].tgz; do
  [ -e "$t" ] || continue
  b=$(basename $t .tgz); f=${b%%--*}; rest=${b#*--}; v=${rest%--*}
  if [ ! -s "$W/main/$f/$v/benchmarks.json" ]; then x $t $W/main; echo "from ${rest##*--}: $f $v"; fi
done
find $W/main -name benchmarks.json | wc -l | sed 's/^/main result sets: /'
find $W/after -name benchmarks.json | wc -l | sed 's/^/after-fix result sets: /'
