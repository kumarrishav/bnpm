<script setup lang="ts">
// Sums of the per-project medians in docs/benchmarks.md, each tool in its fastest mode.
const charts = [
  { title: 'Warm cache', note: 'No lockfile. Total for 10 starter apps', rows: [['bnpm', 0.81], ['Bun', 1.40], ['pnpm', 3.91], ['npm', 80.9]] },
  { title: 'Cold install', note: 'Empty cache. Same 10 apps', rows: [['bnpm', 15.9], ['Bun', 15.7], ['pnpm', 36.0], ['npm', 232.8]] }
] as { title: string; note: string; rows: [string, number][] }[]
const width = (v: number, rows: [string, number][]) => `${Math.max(0.6, (v / Math.max(...rows.map(r => r[1]))) * 100)}%`
</script>

<template>
  <div class="bench">
    <figure v-for="c in charts" :key="c.title">
      <figcaption><strong>{{ c.title }}</strong><span>{{ c.note }}</span></figcaption>
      <div v-for="[name, v] in c.rows" :key="name" class="row" :class="{ me: name === 'bnpm' }">
        <span class="who">{{ name }}</span>
        <span class="track"><span class="bar" :style="{ width: width(v, c.rows) }" /></span>
        <span class="val">{{ v < 10 ? v.toFixed(2) : v.toFixed(1) }} s</span>
      </div>
    </figure>
  </div>
</template>

<style scoped>
.bench { display: grid; grid-template-columns: repeat(auto-fit, minmax(min(100%, 320px), 1fr)); gap: 32px 56px; margin: 24px 0; }
figure { margin: 0; }
figcaption { margin-bottom: 12px; }
figcaption span { display: block; font-size: 14px; color: var(--vp-c-text-2); }
.row { display: grid; grid-template-columns: 56px 1fr 76px; align-items: center; gap: 12px; height: 34px; }
.track { display: block; }
.bar { display: block; height: 14px; border-radius: 0 4px 4px 0; background: var(--vp-c-text-3); }
.me .bar { background: var(--vp-c-brand-2); }
.me .who, .me .val { font-weight: 600; }
.val { text-align: right; font-variant-numeric: tabular-nums; }
</style>
