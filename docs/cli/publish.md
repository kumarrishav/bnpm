# pack, publish

## bnpm pack

Builds the tarball that would be published. Use `--dry-run` to see the file list without writing anything.

```console
$ bnpm pack --dry-run
package: my-lib@1.0.0
  package.json
files: 1, unpacked 255 B, packed 245 B
```

`.npmrc` is never included.

Dependencies listed in `bundleDependencies` (or `bundledDependencies`, or every dependency
with `true`) are packed under `node_modules/`, together with what they depend on, as npm
packs them. Install first so they are on disk.

## bnpm publish

::: warning Experimental
`bnpm publish` covers publishing with a token from `.npmrc`, on an account or package that does
not require two-factor authentication for each publish. It runs npm's lifecycle scripts
(`prepublishOnly`, `prepack`, `prepare`, `postpack`, `publish`, `postpublish`), rewrites
`workspace:` and `catalog:` versions, and packs `bundleDependencies`.

Not supported yet: one-time passwords (`--otp`), `publishConfig` field overrides, trusted
publishing from CI (OIDC), provenance, and publishing every workspace member (`publish -r`).
For those, publish with npm or pnpm. They are planned after 1.0
([#50](https://github.com/kumarrishav/bnpm/issues/50)).
:::

Publishes the package to the registry.

```sh
bnpm publish --dry-run
bnpm publish
```

| Flag | Effect |
|---|---|
| `--tag <tag>` | Publish under a tag other than `latest`, such as `next` |
| `--access public` | Make a scoped package public |
| `--dry-run` | Show what would be published, without publishing |

bnpm refuses to publish a package marked `"private": true`.

### Sign in

There is no `bnpm login`. Create a token on your registry and add it to `~/.npmrc`:

```ini
//registry.npmjs.org/:_authToken=${NPM_TOKEN}
```

To publish somewhere else, set `publishConfig.registry` in `package.json`.

bnpm does not add provenance yet (see the note above). If you need it, publish with npm.
