---
source_file: "apps/web/build.mjs"
type: "code"
community: "Community 437"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_437
---

# build.mjs

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/web/build.mjs](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/build.mjs) · 25 lines

Recent commits:

- 2026-12-08 · `640e565a3` · web: the viewer page, its start file and the runbook

Opening comment:

```text
// Builds the page into dist/: one script, the style, and the licences of what is inside.
```

> [!abstract]- Full source (25 lines)
> ```text
> // Builds the page into dist/: one script, the style, and the licences of what is inside.
> import { copyFileSync, mkdirSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
>
> import { build } from 'esbuild';
>
> rmSync('dist', { recursive: true, force: true });
> mkdirSync('dist');
> const { metafile } = await build({
>   entryPoints: ['src/app.tsx'], outfile: 'dist/app.js', bundle: true, minify: true, format: 'esm',
>   target: 'es2022', jsx: 'automatic', legalComments: 'none', metafile: true,
>   define: { 'process.env.NODE_ENV': '"production"' },
> });
> copyFileSync('index.html', 'dist/index.html');
> copyFileSync('style.css', 'dist/style.css');
> // Every package that ended up in the script, with its licence. One without stops the build.
> const packages = [...new Set(Object.keys(metafile.inputs)
>   .map((f) => /^node_modules\/((?:@[^/]+\/)?[^/]+)\//.exec(f)?.[1]).filter(Boolean))].sort();
> const texts = packages.map((p) => {
>   const { version, license } = JSON.parse(readFileSync(`node_modules/${p}/package.json`, 'utf8'));
>   if (!['MIT', 'Apache-2.0', 'BSD-3-Clause', 'ISC'].includes(license)) throw new Error(`${p}: licence ${license}`);
>   return `${p} ${version} (${license})\n\n${readFileSync(`node_modules/${p}/LICENSE`, 'utf8')}`;
> });
> texts.push(`cpp-httplib 0.67.0 (MIT), in the program that serves this page\n\n${readFileSync('licenses/cpp-httplib.txt', 'utf8')}`);
> writeFileSync('dist/licenses.txt', texts.join(`\n${'-'.repeat(80)}\n\n`));
> console.log(`dist: ${Math.round(metafile.outputs['dist/app.js'].bytes / 1024)} kB, from ${packages.join(', ')}`);
> ```
<!-- context:end -->

## Connections
- [[esbuild]] - `imports_from` [EXTRACTED]
- [[packages]] - `contains` [EXTRACTED]
- [[ref_node_fs]] - `imports_from` [EXTRACTED]
- [[texts]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_437