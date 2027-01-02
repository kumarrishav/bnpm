# bnpm on vlt's package-manager benchmark

vlt's benchmark suite ([vltpkg/benchmarks](https://github.com/vltpkg/benchmarks), published at
[benchmarks.vlt.io](https://benchmarks.vlt.io/package-managers/average)) run with bnpm added as
one more tool, everything else as vlt runs it: the same seven fixtures, the same 13
package-manager scenarios, the same hyperfine settings, cleanup between runs and package
counting, and the same arithmetic for the published "average". Every run used AWS EC2
m7i-flex.large machines (2 vCPU, 8 GB, x86-64, Ubuntu 24.04) and the same tool versions.

| Run | Date | bnpm | Average: bnpm (global store) / bnpm / Bun | Folder |
|---|---|---|---|---|
| 5 | 2027-01-02 | 0.4.4 | 0.345 s / 0.596 s / 0.679 s | [`run5/`](run5/README.md): latest, with a comparison against run 2 |
| 2 | 2026-12-29 | 0.3.3 | 0.315 s / 0.494 s / 0.649 s | [`run2/`](run2/README.md) |
| 1 | 2026-12-29 | 0.3.1 | bnpm failed Babylon.js | [v0.4.3 tag](https://github.com/kumarrishav/bnpm/tree/v0.4.3/bench/vlt): found the workspace bugs fixed in 0.3.2 |

Runs 3 and 4 (0.4.1, 0.4.2) were partial and are not published. They found the bugs fixed in
0.4.3.

Run 5's averages are higher than run 2's because of Babylon.js: bnpm 0.4.x gives its React 18
and React 19 members their own copies of the packages that depend on React, as pnpm does, and
installs 85 more packages there. On the other six fixtures bnpm is 10-14% faster than in run 2,
while most other tools were 3-14% slower that day (Deno 1% faster). [`run5/README.md`](run5/README.md) has the
details.

Each run folder has the results (`results/`), pages in the site's format (`pages/`), the patch
that adds bnpm to the suite (`add-bnpm.pl`), the machine scripts (`aws/`) and the aggregate and
page scripts (`tools/`).
