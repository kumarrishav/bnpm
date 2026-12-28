# Contributing

1. Install [Blood](https://github.com/anomalyco/blood). On Linux you also need `clang`,
   `libcurl4-openssl-dev`, `libssl-dev` and `zlib1g-dev`.
2. Run `blood check` and `blood test` after each change. Before opening a pull request,
   build with `blood build bnpm.main -o bnpm`.
3. Changes that affect speed need numbers. Run `bench/bench.mjs` before and after on the
   same machine, interleaved, and include the medians.
4. Changes that touch extraction, the network layer, tokens or scripts need a test in
   `security_tests.blood` or `store_tests.blood`.

Report security issues privately (see [docs/security.md](docs/security.md)).
