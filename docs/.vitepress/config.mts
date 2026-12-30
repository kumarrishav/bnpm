import { defineConfig } from 'vitepress'

const repo = 'https://github.com/kumarrishav/bnpm'
const site = 'https://kumarrishav.github.io/bnpm/'
const description = 'A fast Node.js package manager written in Blood. Isolated node_modules, strict integrity checks, and install scripts blocked by default.'

export default defineConfig({
  title: 'bnpm',
  description,
  base: '/bnpm/',
  cleanUrls: true,
  lastUpdated: true,
  sitemap: { hostname: site },
  head: [
    ['link', { rel: 'icon', type: 'image/png', href: '/bnpm/favicon.png' }],
    ['link', { rel: 'apple-touch-icon', href: '/bnpm/logo-mark.png' }],
    ['meta', { property: 'og:type', content: 'website' }],
    ['meta', { property: 'og:title', content: 'bnpm: a Node.js package manager written in Blood' }],
    ['meta', { property: 'og:description', content: description }],
    ['meta', { property: 'og:url', content: site }],
    ['meta', { property: 'og:image', content: site + 'og.png' }],
    ['meta', { name: 'twitter:card', content: 'summary_large_image' }]
  ],
  themeConfig: {
    logo: { src: '/logo-mark.png', alt: 'bnpm logo' },
    nav: [
      { text: 'Guide', link: '/guide/getting-started', activeMatch: '/guide/' },
      { text: 'CLI', link: '/commands', activeMatch: '/(cli/|commands)' },
      { text: 'Configuration', link: '/configuration' },
      { text: 'Benchmarks', link: '/benchmarks' },
      { text: 'Releases', link: repo + '/releases' }
    ],
    sidebar: [
      { text: 'Guide', items: [
        { text: 'Getting started', link: '/guide/getting-started' },
        { text: 'Move from npm, pnpm or Bun', link: '/guide/migrate' },
        { text: 'Workspaces', link: '/guide/workspaces' },
        { text: 'node_modules layouts', link: '/guide/layouts' },
        { text: 'Install scripts', link: '/guide/install-scripts' },
        { text: 'Continuous integration', link: '/guide/ci' },
        { text: 'Troubleshooting', link: '/guide/troubleshooting' }
      ] },
      { text: 'CLI', items: [
        { text: 'All commands', link: '/commands' },
        { text: 'install, ci', link: '/cli/install' },
        { text: 'add, remove, update', link: '/cli/add' },
        { text: 'run, exec, dlx', link: '/cli/run' },
        { text: 'list, why, outdated, audit', link: '/cli/inspect' },
        { text: 'patch, link', link: '/cli/patch' },
        { text: 'pack, publish', link: '/cli/publish' },
        { text: 'store, cache', link: '/cli/store' }
      ] },
      { text: 'Reference', items: [
        { text: 'Configuration', link: '/configuration' },
        { text: 'Security model', link: '/security' },
        { text: 'Architecture', link: '/architecture' },
        { text: 'Benchmarks', link: '/benchmarks' },
        { text: 'Older benchmarks (0.3.1)', link: '/benchmarks-starter-apps' }
      ] }
    ],
    outline: [2, 3],
    search: { provider: 'local' },
    socialLinks: [{ icon: 'github', link: repo }],
    editLink: { pattern: repo + '/edit/main/docs/:path', text: 'Edit this page on GitHub' },
    footer: { message: 'MIT licensed. Experimental: not for production use.' }
  }
})
