---
source_file: "apps/web/build.mjs"
type: "code"
community: "Community 437"
location: "L16"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_437
---

# packages

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[build.mjs]] · [apps/web/build.mjs:16](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/build.mjs:16)

```text
// Every package that ended up in the script, with its licence. One without stops the build.
const packages = [...new Set(Object.keys(metafile.inputs)
  .map((f) => /^node_modules\/((?:@[^/]+\/)?[^/]+)\//.exec(f)?.[1]).filter(Boolean))].sort();
```
<!-- context:end -->

## Connections
- [[build.mjs]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_437