// Renders the three result sets into the benchmark report page.
import fs from 'node:fs';
import path from 'node:path';
import { spawnSync } from 'node:child_process';
import { footprint } from './footprint.mjs';

const ROOT = path.dirname(new URL(import.meta.url).pathname);
// RESULTS_DIR holds results-*.json and work/ (defaults to this folder: the macOS run).
const DATA = process.env.RESULTS_DIR || ROOT;
const PLATFORM = process.env.PLATFORM || 'Apple Silicon · macOS 26.4';
const load = (f) => JSON.parse(fs.readFileSync(path.join(DATA, f), 'utf8'));
const SIZES = [
  { id: 'small', name: 'Small', file: 'results-small.json', blurb: 'React 19 app: react, react-dom, zod, clsx, date-fns.' },
  { id: 'mid', name: 'Mid', file: 'results-mid.json', refused: { aube: 'Aube refused this project by default: its release-trust check flagged pino@9.14.0 and exited with code 23, so it has no timings here.' }, blurb: 'Node API service: Express, axios, pg, ioredis, pino, JWT, plus TypeScript, ESLint, Vitest, tsx.' },
  { id: 'large', name: 'Large', file: 'results-fixture.json', fixture: 'fixture', blurb: 'Full-stack app: Next.js 15, React 19, Redux, styled-components, Babel, ESLint 9, Jest, webpack, Vite, Tailwind, TypeScript.' },
];
// SIZES_JSON overrides the project list ([{id,name,file,fixture?,blurb}]) for other app sets.
if (process.env.SIZES_JSON) { SIZES.length = 0; for (const x of JSON.parse(fs.readFileSync(process.env.SIZES_JSON, 'utf8'))) SIZES.push(x); }
const TOOLS = ['bnpm', 'bnpm-gvs', 'bun', 'bun-gvs', 'pnpm', 'pnpm-gvs', 'aube', 'npm'];
const LABEL = { bnpm: 'bnpm', 'bnpm-gvs': 'bnpm · global store', bun: 'Bun 1.5', 'bun-gvs': 'Bun · global store', pnpm: 'pnpm 12.31', 'pnpm-gvs': 'pnpm · global store', aube: 'Aube 2.14', npm: 'npm 11.8' };
const SCEN = [
  ['cold', 'Cold', 'No cache, no lockfile'],
  ['cold+lock', 'Cold + lockfile', 'No cache, lockfile (fresh CI machine)'],
  ['warm', 'Warm', 'Cache, no lockfile'],
  ['warm+lock', 'Warm + lockfile', 'Cache and lockfile, no node_modules (fresh clone)'],
  ['noop', 'Repeat', 'Everything installed; run install again'],
];
const fmtMs = (ms) => (ms >= 10000 ? (ms / 1000).toFixed(1) + ' s' : ms >= 1000 ? (ms / 1000).toFixed(2) + ' s' : Math.round(ms) + ' ms');
const fmtB = (b) => (b >= 1 << 30 ? (b / (1 << 30)).toFixed(2) + ' GB' : b >= 1 << 20 ? (b / (1 << 20)).toFixed(0) + ' MB' : (b / 1024).toFixed(0) + ' KB');
const du = (p) => (fs.existsSync(p) ? Number(spawnSync('du', ['-sk', p], { encoding: 'utf8' }).stdout.split('\t')[0]) * 1024 : 0);

const data = {};
for (const s of SIZES) {
  const R = load(s.file);
  // a tool that failed every run of every scenario refused the project
  s.refused = { ...(s.refused || {}) };
  for (const t of TOOLS) {
    if (R[t] && !s.refused[t] && ['cold', 'cold+lock', 'warm', 'warm+lock'].every((sc) => R[t][sc] && R[t][sc].failed)) {
      s.refused[t] = `${LABEL[t]} failed every run on this project, so it has no timings here.`;
    }
  }
  if (Object.keys(s.refused).length === 0) delete s.refused;
  data[s.id] = { R, tools: TOOLS.filter((t) => R[t] && R[t].cold && !(s.refused && s.refused[t])), foot: {} };
  for (const t of data[s.id].tools) {
    const fx = s.fixture || s.id;
    let base = path.join(DATA, 'work', fx, t);
    if (!fs.existsSync(base)) base = path.join(DATA, 'work', t);
    const lockName = { bnpm: 'bnpm-lock.json', 'bnpm-gvs': 'bnpm-lock.json', bun: 'bun.lock', 'bun-gvs': 'bun.lock', pnpm: 'pnpm-lock.yaml', 'pnpm-gvs': 'pnpm-lock.yaml', aube: 'aube-lock.yaml', npm: 'package-lock.json' }[t];
    const lp = path.join(base, 'proj', lockName);
    if (R[t].footprint) { data[s.id].foot[t] = { ...R[t].footprint, rss: R[t]['warm+lock']?.rss ?? 0 }; continue; }
    data[s.id].foot[t] = {
      ...footprint(path.join(base, 'proj')),
      nm_disk: du(path.join(base, 'proj', 'node_modules')),
      cache: du(path.join(base, 'home')),
      lock: fs.existsSync(lp) ? fs.statSync(lp).size : 0,
      rss: R[t]['warm+lock']?.rss ?? 0,
    };
  }
}

function bars(sz, sid) {
  const { R, tools } = data[sz];
  const rows = tools.map((t) => ({ t, ms: R[t][sid].ms, all: R[t][sid].all }));
  const max = Math.max(...rows.map((r) => r.ms));
  const best = Math.min(...rows.map((r) => r.ms));
  return '<div class="bars">' + rows.sort((a, b) => a.ms - b.ms).map((r) => {
    const x = r.ms / best;
    return `<div class="bar-row${r.t === 'bnpm' ? ' me' : ''}" title="${LABEL[r.t]}: median ${fmtMs(r.ms)}; runs ${r.all.map(fmtMs).join(', ')}">
      <span class="who">${LABEL[r.t]}</span>
      <span class="track"><span class="fill" style="width:${Math.max(0.8, (r.ms / max) * 100).toFixed(2)}%"></span></span>
      <span class="val">${fmtMs(r.ms)}<small>${x < 1.005 ? 'fastest' : x.toFixed(1) + '×'}</small></span></div>`;
  }).join('') + '</div>';
}

// Winner grid: scenario x size
let wins = 0, cells = 0;
const grid = SCEN.map(([sid, name, desc]) => {
  const tds = SIZES.map((s) => {
    const { R, tools } = data[s.id];
    // the grid judges bnpm's default layout against the other tools
    const sorted = tools.filter((t) => t !== 'bnpm-gvs').map((t) => [t, R[t][sid].ms]).sort((a, b) => a[1] - b[1]);
    const [w, wms] = sorted[0];
    const bn = R.bnpm[sid].ms;
    const next = sorted.find(([t]) => t !== 'bnpm');
    cells++;
    if (w === 'bnpm') wins++;
    const leadTxt = w === 'bnpm' ? `${(next[1] / bn) < 1.2 ? Math.round((next[1] / bn - 1) * 100) + '%' : (next[1] / bn).toFixed(1) + '×'} ahead of ${LABEL[next[0]]}` : `${LABEL[w]} ${fmtMs(wms)}`;
    return `<td class="${w === 'bnpm' ? 'win' : 'lose'}"><b>${fmtMs(bn)}</b><span>${w === 'bnpm' ? '' : 'behind · '}${leadTxt}</span></td>`;
  }).join('');
  return `<tr><th scope="row">${name}<span>${desc}</span></th>${tds}</tr>`;
}).join('');

const panels = SIZES.map((s) => {
  const { R, tools, foot } = data[s.id];
  const pk = foot.bnpm.packages;
  const charts = SCEN.map(([sid, name, desc]) => `<div class="scen"><h4>${name}</h4><p class="desc">${desc}</p>${bars(s.id, sid)}</div>`).join('');
  const table = tools.map((t) => `<tr${t === 'bnpm' ? ' class="me"' : ''}><th scope="row">${LABEL[t]}</th>${SCEN.map(([sid]) => `<td>${fmtMs(R[t][sid].ms)}</td>`).join('')}</tr>`).join('');
  const ft = tools.map((t) => { const f = foot[t]; return `<tr${t === 'bnpm' ? ' class="me"' : ''}><th scope="row">${LABEL[t]}</th><td>${f.packages}</td><td>${f.files.toLocaleString('en-US')}</td><td>${fmtB(f.bytes)}</td><td>${fmtB(f.nm_disk)}</td><td>${fmtB(f.cache)}</td><td>${(f.lock / 1024).toFixed(0)} KB</td><td>${(f.rss / (1 << 20)).toFixed(0)} MB</td></tr>`; }).join('');
  return `<section class="panel" id="size-${s.id}" data-size="${s.id}">
    <div class="panel-head"><h3>${s.name} project</h3><p class="desc">${s.blurb} About ${pk} packages once installed.</p>${s.refused ? Object.values(s.refused).map((t) => `<p class="note">${t}</p>`).join('') : ''}</div>
    <div class="grid2">${charts}</div>
    <h4 class="sub">All install times (median of 3)</h4>
    <div class="tablebox"><table><thead><tr><th scope="col" class="l">Tool</th>${SCEN.map(([, n]) => `<th scope="col">${n}</th>`).join('')}</tr></thead><tbody>${table}</tbody></table></div>
    <h4 class="sub">Footprint after install</h4>
    <div class="tablebox"><table><thead><tr><th scope="col" class="l">Tool</th><th scope="col">Packages</th><th scope="col">Files</th><th scope="col">Package bytes</th><th scope="col">node_modules on disk</th><th scope="col">Cache + store</th><th scope="col">Lockfile</th><th scope="col">Peak memory</th></tr></thead><tbody>${ft}</tbody></table></div>
  </section>`;
}).join('');

// Optimization journey on the large project (only where a first-build baseline exists)
let journey = '';
if (fs.existsSync(path.join(DATA, 'results-v1.json'))) {
  const v1 = load('results-v1.json').bnpm, vf = data.large.R.bnpm;
  journey = SCEN.map(([sid, name]) => `<tr><th scope="row">${name}</th><td>${fmtMs(v1[sid].ms)}</td><td>${fmtMs(vf[sid].ms)}</td><td>${(v1[sid].ms / vf[sid].ms).toFixed(1)}×</td></tr>`).join('');
}

const big = data.large.R;
const bestRival = (sid) => data.large.tools.filter((t) => t !== 'bnpm' && t !== 'bnpm-gvs').map((t) => [t, big[t][sid].ms]).sort((a, b) => a[1] - b[1])[0];
const lead = (r) => (r < 1 ? `${Math.round((1 / r - 1) * 100)}% slower` : r < 1.2 ? `${Math.round((r - 1) * 100)}% faster` : `${r.toFixed(1)}× faster`);
const kpi = (sid, label) => { const [t, ms] = bestRival(sid); const r = ms / big.bnpm[sid].ms; return `<div class="kpi"><span class="k-label">${label}, large project</span><b>${fmtMs(big.bnpm[sid].ms)}</b><span>${lead(r)} than ${r < 1 ? 'the fastest' : 'the next best'} (${LABEL[t]}, ${fmtMs(ms)})</span></div>`; };

let tpl = fs.readFileSync(path.join(ROOT, 'report.tpl.html'), 'utf8');
if (!journey) tpl = tpl.replace(/<!-- JOURNEY -->[\s\S]*?<!-- \/JOURNEY -->/, '');
// Platform notes replace the Mac-specific setup notes.
if (process.env.PLATFORM_NOTES) tpl = tpl.replace(/<!-- MAC_NOTE -->[\s\S]*?<!-- \/MAC_NOTE -->/g, '');
tpl = tpl.replace('<!-- PLATFORM_NOTES -->', process.env.PLATFORM_NOTES || '');
const html = tpl
  .replace(/{{PLATFORM}}/g, PLATFORM)
  .replace('{{WINS}}', `${wins} of ${cells}`)
  .replace('{{KPIS}}', kpi('cold', 'Cold install') + kpi('warm', 'Warm cache, no lockfile') + kpi('warm+lock', 'Fresh clone, warm cache'))
  .replace('{{GRID}}', grid)
  .replace('{{PANELS}}', panels)
  .replace('{{JOURNEY}}', journey);
fs.writeFileSync(path.resolve(process.argv[2] || path.join(ROOT, 'report.html')), html);
console.log(`bnpm fastest in ${wins}/${cells} cells`);
for (const s of SIZES) for (const [sid] of SCEN) {
  const { R, tools } = data[s.id];
  console.log(s.id.padEnd(6), sid.padEnd(10), tools.map((t) => [t, R[t][sid].ms]).sort((a, b) => a[1] - b[1]).map(([t, m]) => `${t}=${Math.round(m)}`).join(' '));
}
