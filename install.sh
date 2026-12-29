#!/bin/sh
# bnpm installer: downloads the latest release binary for this platform.
#   curl -fsSL https://raw.githubusercontent.com/kumarrishav/bnpm/main/install.sh | sh
# Set BNPM_INSTALL to choose the folder (default: ~/.bnpm/bin) and BNPM_VERSION to pin a tag.
set -eu
repo="kumarrishav/bnpm"
os=$(uname -s); arch=$(uname -m)
case "$os-$arch" in
  Darwin-arm64) target=macos-arm64 ;;
  Linux-x86_64) target=linux-x64 ;;
  Linux-aarch64|Linux-arm64) target=linux-arm64 ;;
  *) echo "bnpm: no prebuilt binary for $os $arch; build from source (see README)" >&2; exit 1 ;;
esac
version=${BNPM_VERSION:-latest}
if [ "$version" = latest ]; then
  url="https://github.com/$repo/releases/latest/download/bnpm-$target.tar.gz"
else
  url="https://github.com/$repo/releases/download/$version/bnpm-$target.tar.gz"
fi
dest=${BNPM_INSTALL:-$HOME/.bnpm/bin}
mkdir -p "$dest"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
echo "Downloading $url"
curl -fsSL "$url" -o "$tmp/bnpm.tar.gz"
tar -xzf "$tmp/bnpm.tar.gz" -C "$tmp"
mv "$tmp/bnpm" "$dest/bnpm"
chmod +x "$dest/bnpm"
# bnpx: shorthand for `bnpm dlx`, like bunx and pnpx
printf '#!/bin/sh\nexec "$(dirname "$0")/bnpm" dlx "$@"\n' > "$dest/bnpx"
chmod +x "$dest/bnpx"
echo "Installed $("$dest/bnpm" --version) to $dest/bnpm (and bnpx)"
case ":$PATH:" in
  *":$dest:"*) ;;
  *) echo "Add it to your PATH:  export PATH=\"$dest:\$PATH\"" ;;
esac
