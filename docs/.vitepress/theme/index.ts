import { h } from 'vue'
import DefaultTheme from 'vitepress/theme-without-fonts'
import '@fontsource/ibm-plex-sans/400.css'
import '@fontsource/ibm-plex-sans/500.css'
import '@fontsource/ibm-plex-sans/600.css'
import '@fontsource/ibm-plex-mono/400.css'
import '@fontsource/bricolage-grotesque/700.css'
import './style.css'
import HeroTerminal from './HeroTerminal.vue'
import BenchBars from './BenchBars.vue'

export default {
  extends: DefaultTheme,
  Layout: () => h(DefaultTheme.Layout, null, { 'home-hero-image': () => h(HeroTerminal) }),
  enhanceApp({ app }) { app.component('BenchBars', BenchBars) }
}
