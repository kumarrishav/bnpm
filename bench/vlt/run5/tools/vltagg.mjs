// Aggregates vltpkg/benchmarks results (suite/results/<fixture>/<variation>/) the way
// benchmarks.vlt.io does, and writes one JSON for the report.
//   scenario view: each tool's hyperfine mean per fixture, and mean / package count
//   average view (apps/www measurements.ts averageFiles + load.ts trendPoint): per fixture,
//     a tool's mean over the curated scenarios (a failure in any of them fails the tool on
//     that fixture); then the mean over fixtures, ranked only when the tool has every fixture
// Usage: node vltagg.mjs <results dir> <out.json>
import fs from 'node:fs';
import path from 'node:path';

const [dir, out] = process.argv.slice(2);
const SCENARIOS = ['clean', 'cache', 'lockfile', 'node_modules', 'cache+lockfile', 'cache+node_modules',
  'lockfile+node_modules', 'cache+lockfile+node_modules', 'ci', 'add-singleton', 'remove-singleton',
  'add-overlap', 'remove-overlap'];
const FIXTURES = ['next', 'astro', 'vue', 'svelte', 'nuxt', 'large', 'babylon'];
const usable = (r) => typeof r.mean === 'number' && Number.isFinite(r.mean) && (r.exit_codes ?? []).every((c) => c === 0);
const read = (p) => { try { return JSON.parse(fs.readFileSync(p, 'utf8')); } catch { return null; } };

const cells = {}; // [fixture][scenario] = { results: {tool: {mean, stddev, ok, exit}}, counts: {tool: n} }
for (const f of FIXTURES) {
  for (const v of SCENARIOS) {
    const b = read(path.join(dir, f, v, 'benchmarks.json'));
    if (!b) continue;
    const c = read(path.join(dir, f, v, 'package-count.json')) ?? {};
    const results = {};
    for (const r of b.results) {
      results[r.command] = { mean: r.mean, stddev: r.stddev, median: r.median, min: r.min, max: r.max,
        ok: usable(r), exit: (r.exit_codes ?? []).find((x) => x !== 0) ?? 0, runs: (r.times ?? []).length };
    }
    const counts = {};
    for (const [t, x] of Object.entries(c)) counts[t] = x.count;
    (cells[f] ??= {})[v] = { results, counts };
  }
}

// average view
const perFixture = {}; // [fixture][tool] = mean over scenarios | 'failed'
const missing = [];
for (const f of FIXTURES) {
  const runs = SCENARIOS.map((v) => cells[f]?.[v]);
  if (runs.some((r) => !r)) { missing.push([f, SCENARIOS.filter((v) => !cells[f]?.[v])]); continue; }
  const tools = [...new Set(runs.flatMap((r) => Object.keys(r.results)))];
  perFixture[f] = {};
  for (const t of tools) {
    const each = runs.map((r) => r.results[t]);
    if (each.some((r) => r === undefined)) continue;
    perFixture[f][t] = each.some((r) => !r.ok) ? 'failed' : each.reduce((s, r) => s + r.mean, 0) / each.length;
  }
}
const fixturesDone = Object.keys(perFixture);
const tools = [...new Set(fixturesDone.flatMap((f) => Object.keys(perFixture[f])))];
const average = tools.map((t) => {
  const vals = fixturesDone.map((f) => perFixture[f][t]).filter((x) => typeof x === 'number');
  const failedOn = fixturesDone.filter((f) => perFixture[f][t] === 'failed');
  const mean = vals.length ? vals.reduce((a, b) => a + b, 0) / vals.length : null;
  return { tool: t, mean, of: vals.length, complete: vals.length === fixturesDone.length, failedOn };
}).sort((a, b) => (b.complete - a.complete) || (a.mean ?? 1e9) - (b.mean ?? 1e9));

// scenario view: mean over fixtures (meanByTool: failures excluded and flagged), and per-package
const scenarios = {};
for (const v of SCENARIOS) {
  const rows = {};
  for (const f of FIXTURES) {
    const c = cells[f]?.[v];
    if (!c) continue;
    for (const [t, r] of Object.entries(c.results)) {
      const e = (rows[t] ??= { byFixture: {}, perPkg: {}, failed: [] });
      if (!r.ok) { e.failed.push({ fixture: f, exit: r.exit }); continue; }
      e.byFixture[f] = r.mean;
      const n = c.counts[t];
      if (n) e.perPkg[f] = { ms: (r.mean * 1000) / n, count: n };
    }
  }
  scenarios[v] = rows;
}

// wins: fastest tool per (fixture, scenario)
const wins = {};
const cellRank = [];
for (const f of FIXTURES) for (const v of SCENARIOS) {
  const c = cells[f]?.[v];
  if (!c) continue;
  const ok = Object.entries(c.results).filter(([, r]) => r.ok).sort((a, b) => a[1].mean - b[1].mean);
  if (!ok.length) continue;
  wins[ok[0][0]] = (wins[ok[0][0]] ?? 0) + 1;
  const pos = ok.findIndex(([t]) => t === 'bnpm');
  cellRank.push({ fixture: f, scenario: v, winner: ok[0][0], winnerMs: ok[0][1].mean * 1000,
    bnpmRank: pos < 0 ? null : pos + 1, bnpmMs: pos < 0 ? null : ok[pos][1].mean * 1000,
    bnpmFailed: c.results.bnpm && !c.results.bnpm.ok ? c.results.bnpm.exit : null,
    order: ok.map(([t, r]) => [t, Math.round(r.mean * 1000)]) });
}

fs.writeFileSync(out, JSON.stringify({ scenarios: SCENARIOS, fixtures: FIXTURES, cells, perFixture, average, missing, scenarioView: scenarios, wins, cellRank }, null, 1));
console.log('fixtures complete:', fixturesDone.join(' ') || '(none)', missing.length ? `| missing: ${JSON.stringify(missing)}` : '');
console.log('average:', average.map((a) => `${a.tool} ${a.mean === null ? '-' : a.mean.toFixed(2)}${a.complete ? '' : '*'}`).join(' | '));
console.log('wins:', JSON.stringify(wins));
