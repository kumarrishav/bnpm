# Third-party notices

## libdeflate (vendored)

`native/libdeflate/` holds the decompression part of
[libdeflate](https://github.com/ebiggers/libdeflate) v1.27, by Eric Biggers, used under the
MIT license. Its full license text is in `native/libdeflate/COPYING`.

## System libraries (linked, not vendored)

bnpm links against libraries the operating system provides and does not redistribute them:

- **libcurl** (curl license): HTTP/2 and TLS. On Linux it is loaded at run time
  (`libcurl.so.4`).
- **OpenSSL** `libcrypto` (Apache 2.0) on Linux, or CommonCrypto on macOS: SHA-512 and SHA-1.
- **zlib** (zlib license): streaming inflate for very large packages, and gzip for `bnpm pack`.
