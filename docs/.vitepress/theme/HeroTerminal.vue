<template>
  <div class="term" role="img" aria-label="bnpm adding express to a new project in 536 milliseconds">
    <p><b>$</b> bnpm init</p>
    <p class="out">Created package.json</p>
    <p><b>$</b> bnpm add express</p>
    <p class="out">Packages: 68 (68 downloaded)</p>
    <p class="out">Done in 536ms</p>
    <p><b>$</b> bnpm install</p>
    <p class="out">Already up to date (0ms)</p>
  </div>
</template>

<style scoped>
.term { position: absolute; top: 50%; left: 50%; width: min(100%, 400px); transform: translate(-50%, -50%); padding: 22px 24px; border: 1px solid var(--vp-c-divider); border-radius: 10px; background: var(--vp-c-bg-soft); font: 15px/1.9 var(--vp-font-family-mono); text-align: left; }
.term p { margin: 0; }
.term b { color: var(--vp-c-brand-1); font-weight: 400; }
.out { color: var(--vp-c-text-2); }
</style>
