<script setup lang="ts">
// bnpm 0.3.3 on vlt's suite: means over seven projects, from bench/vlt/run2 (see docs/benchmarks.md).
const charts = [
  { title: 'Average install', note: 'Mean of 7 projects and 13 scenarios', rows: [['bnpm --global-store', 0.315], ['bnpm', 0.494], ['Bun', 0.649], ['pnpm', 1.100], ['npm', 4.971]] },
  { title: 'First install', note: 'Nothing cached. Mean of 7 projects', rows: [['bnpm --global-store', 2.186], ['bnpm', 2.227], ['Bun', 2.345], ['pnpm', 4.625], ['npm', 25.035]] }
] as { title: string; note: string; rows: [string, number][] }[]
const width = (v: number, rows: [string, number][]) => `${Math.max(0.6, (v / Math.max(...rows.map(r => r[1]))) * 100)}%`
</script>

<template>
  <div class="bench">
    <figure v-for="c in charts" :key="c.title">
      <figcaption><strong>{{ c.title }}</strong><span>{{ c.note }}</span></figcaption>
      <div v-for="[name, v] in c.rows" :key="name" class="row" :class="{ me: name.startsWith('bnpm') }">
        <span class="who">{{ name }}</span>
        <span class="track"><span class="bar" :style="{ width: width(v, c.rows) }" /></span>
        <span class="val">{{ v < 1 ? `${Math.round(v * 1000)} ms` : `${v.toFixed(v < 10 ? 2 : 1)} s` }}</span>
      </div>
    </figure>
  </div>
</template>

<style scoped>
.bench { display: grid; grid-template-columns: repeat(auto-fit, minmax(min(100%, 320px), 1fr)); gap: 32px 56px; margin: 24px 0; }
figure { margin: 0; }
figcaption { margin-bottom: 12px; }
figcaption span { display: block; font-size: 14px; color: var(--vp-c-text-2); }
.row { display: grid; grid-template-columns: 168px 1fr 64px; align-items: center; gap: 12px; height: 34px; white-space: nowrap; }
.track { display: block; }
.bar { display: block; height: 14px; border-radius: 0 4px 4px 0; background: var(--vp-c-text-3); }
.me .bar { background: var(--vp-c-brand-2); }
.me .who, .me .val { font-weight: 600; }
.val { text-align: right; font-variant-numeric: tabular-nums; }
</style>
