// Footprint of an installed project, layout-agnostic: walks node_modules the way Node's
// resolver sees it (following symlinks), deduplicating package directories by real path.
// Counts distinct name@version, files and bytes of every package the project can reach.
import fs from 'node:fs';
import path from 'node:path';

export function footprint(proj) {
  const nm = path.join(proj, 'node_modules');
  const pkgs = new Set();
  const seenDirs = new Set();
  const seenNm = new Set();
  let files = 0, bytes = 0;
  const countFiles = (dir) => {
    let ents;
    try { ents = fs.readdirSync(dir, { withFileTypes: true }); } catch { return; }
    for (const e of ents) {
      if (e.name === 'node_modules') continue;
      const p = path.join(dir, e.name);
      if (e.isDirectory()) countFiles(p);
      else if (e.isFile()) { files++; try { bytes += fs.statSync(p).size; } catch {} }
    }
  };
  const visitPkg = (p) => {
    let real;
    try { real = fs.realpathSync(p); } catch { return; }
    if (seenDirs.has(real)) return;
    seenDirs.add(real);
    try {
      const pj = JSON.parse(fs.readFileSync(path.join(real, 'package.json'), 'utf8'));
      if (pj.name && pj.version) pkgs.add(pj.name + '@' + pj.version);
    } catch { return; }
    countFiles(real);
    visitNm(path.join(real, 'node_modules'));
    // siblings: the node_modules folder that holds this package (isolated layouts)
    let parent = path.dirname(real);
    if (path.basename(parent).startsWith('@')) parent = path.dirname(parent);
    if (path.basename(parent) === 'node_modules') visitNm(parent);
  };
  const visitNm = (dir) => {
    let real;
    try { real = fs.realpathSync(dir); } catch { return; }
    if (seenNm.has(real)) return;
    seenNm.add(real);
    let ents;
    try { ents = fs.readdirSync(real, { withFileTypes: true }); } catch { return; }
    for (const e of ents) {
      if (e.name.startsWith('.')) continue;
      const p = path.join(real, e.name);
      if (e.name.startsWith('@')) {
        let sub = [];
        try { sub = fs.readdirSync(p); } catch {}
        for (const s of sub) visitPkg(path.join(p, s));
      } else visitPkg(p);
    }
  };
  visitNm(nm);
  return { packages: pkgs.size, files, bytes };
}

if (import.meta.url === `file://${process.argv[1]}`) console.log(footprint(process.argv[2]));
