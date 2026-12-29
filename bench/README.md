# Benchmark harness

- `bench.mjs` runs round-robin rounds over the scenarios (cold, cold + lockfile, warm,
  warm + lockfile, no-op) for every tool and writes one results JSON file per project.
- `footprint.mjs` counts installed packages, files and bytes.
- `size.sh` measures each package manager itself (size on disk, whether it needs Node.js,
  `--version` start-up time) on a clean Ubuntu 24.04; results in `results/size.json`.
- `report.mjs` and `report.tpl.html` render the HTML report.
- `projects/` holds the `package.json` of each scaffolded project that was measured.
- `results/` holds the raw results behind [../docs/benchmarks.md](../docs/benchmarks.md).
- `report.html` is the rendered report.

```sh
# tools: TOOLS_DIR/node_modules/.bin/{pnpm,aube}, TOOLS_DIR/bun/bin/bun; npm from PATH
BNPM_BIN=$(which bnpm) TOOLS_DIR=$PWD/tools RUNS=5 OUT=results/results-x-vue.json node bench.mjs projects/x-vue
RESULTS_DIR=results SIZES_JSON=projects.json PLATFORM="my machine" node report.mjs report.html
```

`TOOLS=bnpm,bun` limits which tools run, and `SCENARIOS=cold,warm` limits the scenarios.
