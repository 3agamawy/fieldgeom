---
source_file: "apps/web/build.mjs"
type: "code"
community: "Community 437"
location: "L18"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_437
---

# texts

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[build.mjs]] · [apps/web/build.mjs:18](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/build.mjs:18)

```text
const texts = packages.map((p) => {
  const { version, license } = JSON.parse(readFileSync(`node_modules/${p}/package.json`, 'utf8'));
  if (!['MIT', 'Apache-2.0', 'BSD-3-Clause', 'ISC'].includes(license)) throw new Error(`${p}: licence ${license}`);
  return `${p} ${version} (${license})\n\n${readFileSync(`node_modules/${p}/LICENSE`, 'utf8')}`;
});
```
<!-- context:end -->

## Connections
- [[build.mjs]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_437