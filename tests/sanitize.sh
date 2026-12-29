#!/bin/sh
# Builds native/bnpm.c with AddressSanitizer and UndefinedBehaviorSanitizer and runs
# tests/native/sanitize.c against it.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
out=$(mktemp -d "${TMPDIR:-/tmp}/bnpm-sanitize.XXXXXX")
trap 'rm -rf "$out"' EXIT
d="$root/native/libdeflate/lib"
srcs="$root/tests/native/sanitize.c $d/deflate_decompress.c $d/gzip_decompress.c $d/crc32.c $d/utils.c $d/x86/cpu_features.c $d/arm/cpu_features.c"
case "$(uname)" in
  Darwin) libs="-lcurl -lz" ;;
  *) libs="-lcrypto -lz -lpthread -ldl" ;;
esac
# shellcheck disable=SC2086
${CC:-clang} -std=gnu11 -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -I"$root/native" -I"$root/native/libdeflate" \
  -Wall -Wno-unused-function -Wno-deprecated-declarations $srcs $libs -o "$out/sanitize"
"$out/sanitize"
