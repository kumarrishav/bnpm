// Writes benchmark pages in the format benchmarks.vlt.io publishes (its Markdown views), from a
// vltpkg/benchmarks results tree (<dir>/<fixture>/<variation>/{benchmarks,package-count}.json).
// One page per scenario plus the derived "average", same sections, same arithmetic:
//   - a scenario's mean per tool is the mean over fixtures of the hyperfine means; a tool
//     ranks only when it completed every fixture; ±RSD is the pooled stddev over the mean
//   - "average" first averages each tool over the 13 scenarios on each fixture (a failure in
//     any of them fails that fixture), then over fixtures (apps/www measurements.ts + load.ts)
//   - per package = mean seconds / packages that tool installed (derived)
// Usage: node vltreport.mjs <results dir> <out dir> <meta.json>
import fs from 'node:fs';
import path from 'node:path';

const [dir, outDir, metaPath] = process.argv.slice(2);
const meta = JSON.parse(fs.readFileSync(metaPath, 'utf8'));
fs.mkdirSync(outDir, { recursive: true });

const SCENARIOS = ['clean', 'cache', 'lockfile', 'node_modules', 'cache+lockfile', 'cache+node_modules',
  'lockfile+node_modules', 'cache+lockfile+node_modules', 'ci', 'add-singleton', 'remove-singleton',
  'add-overlap', 'remove-overlap'];
const DESCRIPTIONS = {
  average: 'Every tool across all of this benchmark\'s scenarios at once.',
  clean: 'A first install on a fresh machine. Every package is resolved, downloaded and linked from scratch.',
  cache: 'The package cache is warm. Nothing else is: no lockfile, no node_modules.',
  lockfile: 'A lockfile pins the graph, but nothing is cached and nothing is installed. Resolution is skipped; download is not.',
  node_modules: 'node_modules is already populated. The question is how quickly a tool can decide there is little to do.',
  'cache+lockfile': 'Cache and lockfile both warm. No node_modules to reuse.',
  'cache+node_modules': 'Cache and node_modules present, with no lockfile to pin the graph.',
  'lockfile+node_modules': 'Lockfile and node_modules present, with a cold cache.',
  'cache+lockfile+node_modules': 'Everything warm. The best case, and usually dominated by how fast a tool can decide it has nothing to do.',
  ci: 'The tool\'s CI-oriented install — npm ci and its equivalents. Requires a lockfile and installs strictly from it.',
  'add-singleton': 'Add one never-before-fetched package with zero dependencies (@vltpkg/xdg) to an installed project: lockfile, node_modules and the project\'s cache all present.',
  'remove-singleton': 'Remove that zero-dependency package again from an installed project that has it.',
  'add-overlap': 'Add one never-before-fetched package whose own dependencies are mostly already in the project\'s graph, so the tool must resolve and dedupe against what is installed.',
  'remove-overlap': 'Remove that overlapping package again; its shared dependencies must stay, only what it alone needed goes.',
};
const FIXTURE_LABEL = { astro: 'Astro', babylon: 'Babylon.js', large: 'Large', next: 'Next.js', nuxt: 'Nuxt', svelte: 'Svelte', vue: 'Vue' };
const FIXTURES = Object.keys(FIXTURE_LABEL).sort((a, b) => FIXTURE_LABEL[a].localeCompare(FIXTURE_LABEL[b]));
const TOOL_LABEL = { zpm: 'yarn (zpm)', berry: 'yarn (berry)', bnpmgvs: 'bnpm (global store)' };
const label = (t) => TOOL_LABEL[t] ?? t;
const BASE = 'npm';

const usable = (r) => typeof r.mean === 'number' && Number.isFinite(r.mean) && (r.exit_codes ?? []).every((c) => c === 0);
const read = (p) => { try { return JSON.parse(fs.readFileSync(p, 'utf8')); } catch { return null; } };

// ---- number formats (as the site prints them)
const sig3 = (x) => Number(x.toPrecision(3)).toString();
const fmtTime = (s) => (s < 1 ? `${Math.round(s * 1000)}ms` : `${sig3(s)}s`);
const fmtSec = (s) => String(Number(s.toFixed(3)));
const fmtMs = (ms) => `${ms.toFixed(1)}ms`;
const ratio = (r) => (r < 2 ? r.toFixed(2) : r.toFixed(1));
const against = (tool, base) => {
  if (base === undefined || tool === undefined) return '—';
  if (Math.abs(tool - base) < 1e-12) return 'baseline';
  return tool < base ? `${ratio(base / tool)}× faster` : `${ratio(tool / base)}× slower`;
};
const pct = (x) => `${(x * 100).toFixed(1)}%`;
const table = (head, rows) => [`| ${head.join(' | ')} |`, `| ${head.map(() => '---').join(' | ')} |`, ...rows.map((r) => `| ${r.join(' | ')} |`)].join('\n');

// ---- load
const cell = {}; // cell[fixture][scenario] = { results: {tool: r}, counts: {tool: n} }
for (const f of FIXTURES) for (const v of SCENARIOS) {
  const b = read(path.join(dir, f, v, 'benchmarks.json'));
  if (!b) continue;
  const c = read(path.join(dir, f, v, 'package-count.json')) ?? {};
  const results = Object.fromEntries(b.results.map((r) => [r.command, r]));
  const counts = Object.fromEntries(Object.entries(c).map(([t, x]) => [t, x.count]));
  (cell[f] ??= {})[v] = { results, counts };
}

// A "file" per fixture: { fixture, results: {tool: {mean, stddev, ok, exit}} }
const scenarioFiles = (v) => FIXTURES.filter((f) => cell[f]?.[v]).map((f) => {
  const { results } = cell[f][v];
  return { fixture: f, results: Object.fromEntries(Object.entries(results).map(([t, r]) => [t, {
    mean: r.mean, stddev: r.stddev, ok: usable(r), exit: (r.exit_codes ?? []).find((c) => c !== 0) ?? 0 }])) };
});
const averageFiles = () => FIXTURES.filter((f) => SCENARIOS.every((v) => cell[f]?.[v])).map((f) => {
  const runs = SCENARIOS.map((v) => cell[f][v].results);
  const tools = [...new Set(runs.flatMap((r) => Object.keys(r)))];
  const results = {};
  for (const t of tools) {
    const each = runs.map((r) => r[t]);
    if (each.some((r) => r === undefined)) continue;
    const bad = each.find((r) => !usable(r));
    if (bad) { results[t] = { mean: NaN, stddev: NaN, ok: false, exit: (bad.exit_codes ?? []).find((c) => c !== 0) ?? 1 }; continue; }
    const avg = (pick) => each.reduce((s, r) => s + pick(r), 0) / each.length;
    results[t] = { mean: avg((r) => r.mean), stddev: Math.sqrt(avg((r) => (Number.isFinite(r.stddev) ? r.stddev ** 2 : 0))), ok: true, exit: 0 };
  }
  return { fixture: f, results };
});

function summarise(files) {
  const acc = new Map();
  const failed = {};
  for (const { fixture, results } of files) for (const [t, r] of Object.entries(results)) {
    if (!r.ok) { (failed[t] ??= []).push({ fixture, exit: r.exit }); continue; }
    const e = acc.get(t) ?? { sum: 0, varSum: 0, n: 0, by: {} };
    e.sum += r.mean; e.varSum += Number.isFinite(r.stddev) ? r.stddev ** 2 : 0; e.n += 1; e.by[fixture] = r.mean;
    acc.set(t, e);
  }
  const rows = [...acc.entries()].map(([t, e]) => ({ tool: t, mean: e.sum / e.n, rsd: e.sum > 0 ? Math.sqrt(e.varSum / e.n) / (e.sum / e.n) : 0,
    n: e.n, complete: e.n >= files.length, by: e.by }));
  const ranked = rows.filter((r) => r.complete).sort((a, b) => a.mean - b.mean);
  const partial = rows.filter((r) => !r.complete).sort((a, b) => a.mean - b.mean);
  return { ranked, partial, failed, fixtures: files.map((f) => f.fixture) };
}

function page(variation) {
  const isAvg = variation === 'average';
  const files = isAvg ? averageFiles() : scenarioFiles(variation);
  const { ranked, partial, failed, fixtures } = summarise(files);
  const base = ranked.find((r) => r.tool === BASE)?.mean;
  const top = ranked[0];
  const L = [];
  const title = isAvg ? 'average' : variation;
  L.push('---', `title: "Package managers — ${meta.title}"`, `scenario: "${title}"`, '---', '');
  L.push(`1. [${meta.title}](README.md)`, '2. Package managers', `3. ${title}`, '', title, '');
  if (isAvg) L.push('- derived', `- mean of ${SCENARIOS.length} scenarios`, '');
  L.push(base === undefined ? `# \`${label(top.tool)}\` is fastest at ${fmtTime(top.mean)}.` : `# \`${label(top.tool)}\` is fastest at ${fmtTime(top.mean)}, ${ratio(base / top.mean)}× faster than \`npm\`.`, '');
  if (base === undefined) L.push('The baseline, npm, did not complete every fixture here, so no figure is relative to it.', '');
  L.push(DESCRIPTIONS[variation], '');
  const measured = isAvg ? `mean install time across ${fixtures.length} fixtures, averaged over ${SCENARIOS.length} scenarios` : `mean install time across ${fixtures.length} fixtures`;
  L.push(`${measured[0].toUpperCase()}${measured.slice(1)}, from the run of ${meta.runDate} on ${meta.machine}.`, '');
  if (isAvg) L.push(`Mean of: ${SCENARIOS.join(', ')}.`, '');
  L.push(`- Run: ${meta.runDate}, one run (no trend window).`,
    `- Measured: ${measured}${isAvg ? ' (derived, not measured)' : ''}, on ${meta.machine}.`,
    `- Filters in effect:`, `  - fixture: all (${fixtures.map((f) => f).join(', ')})`, '  - hidden tools: none', '  - excluded runs: none', '');
  const won = fixtures.filter((f) => {
    const ok = files.find((x) => x.fixture === f).results;
    const best = Object.entries(ok).filter(([, r]) => r.ok).sort((a, b) => a[1].mean - b[1].mean)[0];
    return best && best[0] === top.tool;
  }).length;
  const spread = ranked[ranked.length - 1].mean / top.mean;
  L.push(`**Fastest mean install**: ${fmtTime(top.mean)}`, '', label(top.tool), '',
    ...(base === undefined ? ['**Against npm**: —', '', 'npm did not complete every fixture', ''] : [`**Against npm**: ${ratio(base / top.mean)}×`, '', 'faster, on the mean', '']),
    `**Fixtures won**: ${won} / ${fixtures.length}`, '', `where ${label(top.tool)} was fastest outright`, '',
    `**Spread**: ${ratio(spread)}×`, '', 'between the slowest and fastest tools that completed every fixture', '');
  L.push(`Disclosure. ${meta.disclosure}`, '');

  L.push('## Leaderboard', '', 'Ranked by mean install time; lower is faster. ±RSD is the pooled relative standard deviation.', '');
  L.push(table(['#', 'Tool', 'Key', 'Mean (s)', '±RSD', 'Against npm', 'Fixtures', 'Version'],
    ranked.map((r, i) => [i + 1, label(r.tool), r.tool, fmtSec(r.mean), pct(r.rsd), against(r.mean, base), `${r.n}/${fixtures.length}`, meta.versions[r.tool] ?? '—'])));
  if (partial.length) {
    L.push('', 'Partial (did not complete every fixture, so not ranked):', '');
    L.push(table(['Tool', 'Mean (s)', 'Fixtures'], partial.map((r) => [label(r.tool), fmtSec(r.mean), `${r.n}/${fixtures.length}`])));
  }
  L.push('', '## Install time', '');
  L.push('### Total install time by tool', '', `Mean across all ${fixtures.length} fixtures, fastest first; only tools that completed every fixture.`, '');
  L.push(table(['Tool', 'Time', 'Against npm'], ranked.map((r) => [label(r.tool), fmtTime(r.mean), against(r.mean, base)])));
  L.push('', '### Total install time by fixture', '', 'Each fixture\'s tools, fastest first. A tool is listed on every fixture it finished; a failed run is named, not timed.', '');
  for (const f of fixtures) {
    const res = files.find((x) => x.fixture === f).results;
    const ok = Object.entries(res).filter(([, r]) => r.ok).sort((a, b) => a[1].mean - b[1].mean);
    const b = res[BASE]?.ok ? res[BASE].mean : undefined;
    L.push(`#### ${FIXTURE_LABEL[f]}`, '');
    L.push(table(['Tool', 'Time', 'Against npm'], [
      ...ok.map(([t, r]) => [label(t), fmtTime(r.mean), against(r.mean, b)]),
      ...Object.entries(res).filter(([, r]) => !r.ok).map(([t, r]) => [label(t), `DNF (exit ${r.exit})`, '—'])]));
    L.push('');
  }
  L.push('### Total install time data', '', 'Mean seconds per fixture. DNF: the run exited non-zero and is excluded from every figure. —: not run on that fixture.', '');
  const allTools = [...ranked, ...partial].map((r) => r.tool).concat(Object.keys(failed).filter((t) => ![...ranked, ...partial].some((r) => r.tool === t)));
  L.push(table(['Tool', ...fixtures.map((f) => FIXTURE_LABEL[f])], allTools.map((t) => [label(t), ...fixtures.map((f) => {
    const r = files.find((x) => x.fixture === f).results[t];
    return r === undefined ? '—' : r.ok ? fmtSec(r.mean) : 'DNF';
  })])));
  if (Object.keys(failed).length) {
    L.push('', '#### DNF', '');
    for (const [t, fs_] of Object.entries(failed)) L.push(`- ${label(t)}: ${fs_.map((x) => `${FIXTURE_LABEL[x.fixture]} (exit ${x.exit})`).join(', ')}`);
  }

  if (!isAvg) {
    // per package (derived)
    const per = {}; // tool -> fixture -> ms
    for (const f of fixtures) {
      const c = cell[f][variation];
      for (const [t, r] of Object.entries(c.results)) {
        if (!usable(r) || !c.counts[t]) continue;
        (per[t] ??= {})[f] = (r.mean * 1000) / c.counts[t];
      }
    }
    const perRows = Object.entries(per).filter(([, by]) => fixtures.every((f) => by[f] !== undefined))
      .map(([t, by]) => ({ tool: t, ms: fixtures.reduce((s, f) => s + by[f], 0) / fixtures.length })).sort((a, b) => a.ms - b.ms);
    const pbase = perRows.find((r) => r.tool === BASE)?.ms;
    L.push('', '## Per-package install time', '', 'Derived: install time divided by the number of packages the tool installed. A tool with a time but no published package count is left out rather than divided by a guess.', '');
    L.push('### Per-package time by tool', '', 'Milliseconds per installed package, mean across fixtures, fastest first; only tools with a value on every fixture.', '');
    L.push(table(['Tool', 'Per package', 'Against npm'], perRows.map((r) => [label(r.tool), fmtMs(r.ms), against(r.ms, pbase)])));
    L.push('', '### Per-package time data', '', 'Milliseconds per installed package, per fixture.', '');
    L.push(table(['Tool', ...fixtures.map((f) => FIXTURE_LABEL[f])], allTools.filter((t) => per[t]).map((t) => [label(t), ...fixtures.map((f) => (per[t][f] === undefined ? '—' : per[t][f].toFixed(2)))])));
    L.push('', '## Install footprint', '', '### Package count', '', 'Packages each tool installed, counted from the installed tree after the run.', '');
    L.push(table(['Tool', ...fixtures.map((f) => FIXTURE_LABEL[f])], allTools.map((t) => [label(t), ...fixtures.map((f) => cell[f][variation].counts[t] ?? '—')])));
  }

  L.push('', '## Caveats', '', ...meta.caveats.map((c) => `- ${c}`), '');
  L.push('## Method', '', meta.method, '');
  L.push('## Environment', '', ...meta.environment.map((e) => `- ${e}`), '');
  L.push('## Data & source', '', ...meta.sources.map((s) => `- ${s}`), '');
  const name = isAvg ? 'average' : variation;
  fs.writeFileSync(path.join(outDir, `${name}.md`), L.join('\n') + '\n');
  return { name, top, ranked, partial, failed, fixtures, base };
}

const pages = ['average', ...SCENARIOS].map((v) => page(v));
// machine-readable summary for the README and docs
const summary = pages.map((p) => ({ scenario: p.name, fixtures: p.fixtures.length,
  ranked: p.ranked.map((r) => ({ tool: r.tool, mean: r.mean, rsd: r.rsd })), partial: p.partial.map((r) => ({ tool: r.tool, mean: r.mean, of: r.n })),
  failed: p.failed }));
fs.writeFileSync(path.join(outDir, 'summary.json'), JSON.stringify(summary, null, 1) + '\n');
for (const p of pages) console.log(p.name.padEnd(28), p.ranked.slice(0, 5).map((r) => `${r.tool} ${fmtTime(r.mean)}`).join(' | '));
