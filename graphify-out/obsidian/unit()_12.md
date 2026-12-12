---
source_file: "apps/web/src/doc.ts"
type: "code"
community: "Community 74"
location: "L212"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# unit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[doc.ts]] · [apps/web/src/doc.ts:212](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/doc.ts:212)

```text
const unit = (a: Vec): Vec => { const n = Math.hypot(...a) || 1; return [a[0] / n, a[1] / n, a[2] / n]; };
```
<!-- context:end -->

## Connections
- [[doc.ts]] - `contains` [EXTRACTED]
- [[frame()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74