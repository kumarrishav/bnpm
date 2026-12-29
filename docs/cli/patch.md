# patch, link

## bnpm patch

Fixes a dependency without waiting for a new release. Patches need `git` installed.

1. Make a copy to edit:

   ```console
   $ bnpm patch ms
   Edit ms@2.1.3 in:
     /tmp/bnpm-patch-ms@2.1.3
   ```

2. Edit the files in that folder.

3. Save the patch, using the command that step 1 printed:

   ```sh
   bnpm patch-commit '/tmp/bnpm-patch-ms@2.1.3'
   ```

4. Apply it:

   ```sh
   bnpm install
   ```

The patch is saved in `patches/` and listed under `patchedDependencies` in `package.json`. Commit both.

## bnpm link

Uses a package from your disk, so you can test changes to it in another project.

```sh
bnpm link ../my-lib       # link a folder
```

Or register it once, then link it by name:

```sh
cd my-lib && bnpm link
cd ../my-app && bnpm link my-lib
```

The link is not saved in `package.json`. For a permanent one, add `"my-lib": "link:../my-lib"` to your dependencies.
