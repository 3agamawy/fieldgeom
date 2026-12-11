---
source_file: "apps/web/src/panels.tsx"
type: "code"
community: "Community 107"
location: "L101"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# placesOf()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[panels.tsx]] · [apps/web/src/panels.tsx:101](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/panels.tsx:101)

```text
// The places of a branch and of the branches under it.
const placesOf = (b: Branch): string[] => [...b.places.map((p) => `${p.instance}`), ...b.branches.flatMap(placesOf)];
```
<!-- context:end -->

## Connections
- [[BranchTick()]] - `calls` [EXTRACTED]
- [[panels.tsx]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107