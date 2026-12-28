// Round-robin benchmark: within each scenario, every run executes all tools (rotating order)
// before the next run starts, so network drift hits every tool equally. Warm scenarios get an
// unmeasured warm-up install right before each measured run, so no tool's metadata cache is
// ever stale. Writes results-<fixture>.json in the same shape report.mjs reads.
import { spawnSync } from 'node:child_process';
import fs from 'node:fs';
import path from 'node:path';
import { footprint } from './footprint.mjs';

const ROOT = path.dirname(new URL(import.meta.url).pathname);
const FX = process.argv[2] || 'fixture';
const FIXTURE = path.join(ROOT, FX, 'package.json');
const du = (p) => (fs.existsSync(p) ? Number(spawnSync('du', ['-sk', p], { encoding: 'utf8' }).stdout.split('\t')[0]) * 1024 : 0);
const RUNS = Number(process.env.RUNS || 3);
const T = process.env.TOOLS_DIR || path.join(ROOT, 'tools');
const LINUX = process.platform === 'linux';
const WORK = path.join(ROOT, 'work', FX);
const OUT = path.join(ROOT, process.env.OUT || `results-${FX}.json`);

const tools = {
  bnpm: { cmd: [process.env.BNPM_BIN || path.join(process.env.HOME, 'src/bnpm/bnpm'), 'install'], lock: 'bnpm-lock.json' },
  'bnpm-gvs': { cmd: [process.env.BNPM_BIN || path.join(process.env.HOME, 'src/bnpm/bnpm'), 'install', '--global-store'], lock: 'bnpm-lock.json' },
  pnpm: { cmd: [path.join(T, 'node_modules/.bin/pnpm'), 'install', '--reporter=silent'], lock: 'pnpm-lock.yaml', files: { 'pnpm-workspace.yaml': 'strictDepBuilds: false\n' } },
  'pnpm-gvs': { cmd: [path.join(T, 'node_modules/.bin/pnpm'), 'install', '--reporter=silent'], lock: 'pnpm-lock.yaml', files: { 'pnpm-workspace.yaml': 'strictDepBuilds: false\nvirtualStoreType: global\n' } },
  bun: { cmd: [path.join(T, 'bun/bin/bun'), 'install', '--silent'], lock: 'bun.lock' },
  'bun-gvs': { cmd: [path.join(T, 'bun/bin/bun'), 'install', '--silent', '--linker', 'isolated'], lock: 'bun.lock', env: { BUN_INSTALL_GLOBAL_STORE: '1' } },
  aube: { cmd: [path.join(T, 'node_modules/.bin/aube'), 'install'], lock: 'aube-lock.yaml' },
  npm: { cmd: ['npm', 'install', '--no-audit', '--no-fund', '--loglevel=error'], lock: 'package-lock.json' },
};
const only = (process.env.TOOLS || Object.keys(tools).join(',')).split(',');
const scenarios = (process.env.SCENARIOS || 'cold,cold+lock,warm,warm+lock,noop').split(',');
const rm = (p) => fs.rmSync(p, { recursive: true, force: true });
const dirs = (t) => ({ proj: path.join(WORK, t, 'proj'), home: path.join(WORK, t, 'home') });

function run(name) {
  const t = tools[name];
  const { proj, home } = dirs(name);
  const env = { ...process.env, ...(t.env || {}), HOME: home, CI: '', npm_config_yes: 'true', PATH: `${path.dirname(t.cmd[0])}:${process.env.PATH}` };
  delete env.BNPM_STORE;
  const t0 = process.hrtime.bigint();
  const r = spawnSync('/usr/bin/time', [LINUX ? '-v' : '-l', ...t.cmd], { cwd: proj, env, encoding: 'utf8', maxBuffer: 1 << 26 });
  const ms = Number(process.hrtime.bigint() - t0) / 1e6;
  const rss = LINUX
    ? Number((r.stderr.match(/Maximum resident set size \(kbytes\): (\d+)/) || [])[1] || 0) * 1024
    : Number((r.stderr.match(/(\d+)\s+maximum resident set size/) || [])[1] || 0);
  const user = Number((r.stderr.match(LINUX ? /User time \(seconds\): ([\d.]+)/ : /([\d.]+) user/) || [])[1] || 0);
  const sys = Number((r.stderr.match(LINUX ? /System time \(seconds\): ([\d.]+)/ : /([\d.]+) sys/) || [])[1] || 0);
  if (r.status !== 0) console.error(`!! ${name} exited ${r.status}: ${(r.stdout + r.stderr).split('\n').filter((l) => !/^\t/.test(l)).slice(0, 12).join('\n')}`);
  return { ms, rss, user, sys, ok: r.status === 0 };
}

function reset(name) {
  const { proj } = dirs(name);
  fs.mkdirSync(proj, { recursive: true });
  fs.copyFileSync(FIXTURE, path.join(proj, 'package.json'));
  for (const [f, text] of Object.entries(tools[name].files || {})) fs.writeFileSync(path.join(proj, f), text);
}

// Each tool's own lockfile, made once by an unmeasured install.
const lockText = {};
for (const name of only) {
  const { proj, home } = dirs(name);
  rm(path.join(WORK, name));
  reset(name);
  fs.mkdirSync(home, { recursive: true });
  run(name);
  const lp = path.join(proj, tools[name].lock);
  lockText[name] = fs.existsSync(lp) ? fs.readFileSync(lp) : null;
  process.stderr.write(`${FX} setup ${name}: lockfile ${lockText[name] ? 'ok' : 'MISSING'}\n`);
}

function prepare(name, sc) {
  const { proj, home } = dirs(name);
  reset(name);
  const lp = path.join(proj, tools[name].lock);
  const putLock = () => { if (lockText[name]) fs.writeFileSync(lp, lockText[name]); };
  if (sc === 'cold') { rm(home); rm(path.join(proj, 'node_modules')); rm(lp); }
  if (sc === 'cold+lock') { rm(home); rm(path.join(proj, 'node_modules')); putLock(); }
  if (sc === 'warm') {
    // warm-up right now so cached metadata is fresh, then drop node_modules and the lockfile
    fs.mkdirSync(home, { recursive: true });
    rm(path.join(proj, 'node_modules')); rm(lp); run(name);
    rm(path.join(proj, 'node_modules')); rm(lp);
  }
  if (sc === 'warm+lock') {
    fs.mkdirSync(home, { recursive: true });
    putLock(); rm(path.join(proj, 'node_modules')); run(name);
    rm(path.join(proj, 'node_modules')); putLock();
  }
  if (sc === 'noop') {
    fs.mkdirSync(home, { recursive: true });
    putLock(); run(name);
  }
}

const median = (xs) => [...xs].sort((a, b) => a - b)[Math.floor(xs.length / 2)];
const results = {};
for (const n of only) results[n] = {};
for (const sc of scenarios) {
  const acc = Object.fromEntries(only.map((n) => [n, []]));
  for (let r = 0; r < RUNS; r++) {
    const order = only.slice(r % only.length).concat(only.slice(0, r % only.length));
    for (const name of order) {
      prepare(name, sc);
      const m = run(name);
      acc[name].push(m);
      process.stderr.write(`${FX} ${sc} round ${r + 1} ${name}: ${Math.round(m.ms)}ms${m.ok ? '' : ' FAILED'}\n`);
    }
  }
  for (const name of only) {
    const xs = acc[name];
    results[name][sc] = {
      ms: median(xs.map((x) => x.ms)), all: xs.map((x) => Math.round(x.ms)), rss: median(xs.map((x) => x.rss)),
      user: median(xs.map((x) => x.user)), sys: median(xs.map((x) => x.sys)), failed: xs.every((x) => !x.ok), roundRobin: true,
    };
  }
  fs.writeFileSync(OUT, JSON.stringify(results, null, 2));
}
// Footprint while each tool's last install is still on disk (warm+lock then noop left it in
// place), then free the space if asked (small disks).
for (const name of only) {
  const { proj, home } = dirs(name);
  const lp = path.join(proj, tools[name].lock);
  results[name].footprint = {
    ...footprint(proj),
    nm_disk: du(path.join(proj, 'node_modules')),
    cache: du(home),
    lock: fs.existsSync(lp) ? fs.statSync(lp).size : 0,
  };
}
fs.writeFileSync(OUT, JSON.stringify(results, null, 2));
if (process.env.FREE_SPACE) rm(WORK);
console.log(`${FX} done`);
