# Continuous integration

Use `bnpm ci`. It installs exactly what `bnpm-lock.json` says, and fails if the lockfile does not match `package.json`.

::: warning
bnpm is not ready for production pipelines. Use it in CI to test bnpm itself, or on projects where a failed or wrong install is acceptable.
:::

## GitHub Actions

```yaml
name: ci
on: [push, pull_request]
jobs:
  test:
    runs-on: ubuntu-24.04
    steps:
      - uses: actions/checkout@v4
      - uses: actions/setup-node@v4
        with:
          node-version: 24
      - name: Install bnpm
        run: |
          curl -fsSL https://raw.githubusercontent.com/kumarrishav/bnpm/main/install.sh | BNPM_VERSION=v0.4.2 sh
          echo "$HOME/.bnpm/bin" >> "$GITHUB_PATH"
      - uses: actions/cache@v4
        with:
          path: ~/.cache/bnpm/v1
          key: bnpm-${{ runner.os }}-${{ hashFiles('**/bnpm-lock.json') }}
          restore-keys: bnpm-${{ runner.os }}-
      - run: bnpm ci
      - run: bnpm run test
```

Use `ubuntu-24.04` or newer, because the Linux build needs glibc 2.38. Pinning `BNPM_VERSION` keeps a new release from changing your builds.

## Fail on known vulnerabilities

`bnpm audit` exits with an error when it finds any. Set a level to ignore the less serious ones:

```sh
bnpm audit --audit-level high
```

## Private registries

Keep the token in a secret and refer to it from `.npmrc`:

```ini
@acme:registry=https://npm.acme.dev/
//npm.acme.dev/:_authToken=${ACME_TOKEN}
```
