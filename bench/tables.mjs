// Prints the Markdown result tables for docs/benchmarks.md from bench/results.
// Usage: node tables.mjs summary | node tables.mjs projects
import fs from 'node:fs';
import path from 'node:path';

const ROOT = path.dirname(new URL(import.meta.url).pathname);
const P = JSON.parse(fs.readFileSync(path.join(ROOT, 'projects.json'), 'utf8'));
const SC = ['cold', 'cold+lock', 'warm', 'warm+lock', 'noop'];
const ROWS = ['bnpm', 'bnpm-gvs', 'bun', 'bun-gvs', 'pnpm', 'pnpm-gvs', 'aube', 'npm'];
const NAME = { bnpm: 'bnpm', 'bnpm-gvs': 'bnpm global store', bun: 'Bun', 'bun-gvs': 'Bun global store', pnpm: 'pnpm', 'pnpm-gvs': 'pnpm global store', aube: 'Aube', npm: 'npm' };
const fmt = (ms) => (ms >= 10000 ? (ms / 1000).toFixed(1) + ' s' : Math.round(ms).toLocaleString('en-US'));
const load = (p) => JSON.parse(fs.readFileSync(path.join(ROOT, 'results', p.file), 'utf8'));
const ok = (R, t, s) => R[t] && R[t][s] && !R[t][s].failed;

if (process.argv[2] === 'summary') {
  console.log('| Project | Packages | Cold | Cold + lockfile | Warm | Warm + lockfile | No-op |');
  console.log('|---|---|---|---|---|---|---|');
  for (const p of P) {
    const R = load(p);
    const cells = SC.map((s) => {
      const me = R.bnpm[s].ms;
      // the fastest other tool, in any mode (bnpm's own global store is not a rival)
      const [t, ms] = ROWS.filter((t) => !t.startsWith('bnpm') && ok(R, t, s)).map((t) => [t, R[t][s].ms]).sort((a, b) => a[1] - b[1])[0];
      return me <= ms ? `**${fmt(me)}** vs ${fmt(ms)} (${NAME[t]})` : `${fmt(me)} vs **${fmt(ms)}** (${NAME[t]})`;
    });
    console.log(`| ${p.name} | ${R.bnpm.footprint?.packages ?? ''} | ${cells.join(' | ')} |`);
  }
} else {
  for (const p of P) {
    const R = load(p);
    console.log(`### ${p.name}\n\n${p.blurb}\n`);
    console.log('| Tool | Cold | Cold + lockfile | Warm | Warm + lockfile | No-op |');
    console.log('|---|---|---|---|---|---|');
    const best = Object.fromEntries(SC.map((s) => [s, Math.min(...ROWS.filter((t) => ok(R, t, s)).map((t) => R[t][s].ms))]));
    for (const t of ROWS) {
      if (!R[t]) continue;
      const cells = SC.map((s) => (ok(R, t, s) ? (R[t][s].ms === best[s] ? `**${fmt(R[t][s].ms)}**` : fmt(R[t][s].ms)) : 'failed'));
      console.log(`| ${NAME[t]} | ${cells.join(' | ')} |`);
    }
    const cpu = (t, s) => `${(R[t][s].user + R[t][s].sys).toFixed(2)} s, ${Math.round(R[t][s].rss / 1048576)} MB`;
    const pk = ['bnpm', 'bun', 'npm'].map((t) => `${NAME[t]} ${R[t]?.footprint?.packages ?? '?'}`).join(', ');
    console.log(`\nCPU seconds (user + system) and peak memory, cold / cold + lockfile: bnpm ${cpu('bnpm', 'cold')} / ${cpu('bnpm', 'cold+lock')}; Bun ${cpu('bun', 'cold')} / ${cpu('bun', 'cold+lock')}. Installed packages: ${pk}.\n`);
  }
}
