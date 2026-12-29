# store, cache

bnpm keeps every package it downloads in one store and reuses it across projects.

| System | Default location |
|---|---|
| macOS | `~/Library/Caches/bnpm/v1` |
| Linux | `~/.cache/bnpm/v1` |

Set `BNPM_STORE` to move it. Keep it on the same disk as your projects, because hard links and clones don't work across disks.

## bnpm store path

Prints where the store is.

## bnpm store prune

Removes leftovers from interrupted installs. On Linux it also removes packages that no project uses.

On macOS it cannot tell which packages are in use, so it keeps them. It never removes packages from the global store.

## bnpm cache clean

Removes cached registry data. Downloaded packages stay in the store.

## Delete everything

Delete the folder that `bnpm store path` prints. Projects that use the [global store](/guide/layouts#global-store) stop working until you run `bnpm install` in them again.
