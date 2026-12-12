---
source_file: "apps/web/src/look.ts"
type: "code"
community: "Community 270"
location: "L224"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_270
---

# Hidden

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[look.ts]] · [apps/web/src/look.ts:224](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/look.ts:224)

```text
export interface Hidden {
  faces: Set<number>;   // every patch that is off
  places: Set<number>;  // those of them whose whole part or shape is off
  edge: (instance: number, faces: number[]) => boolean;
}
```
<!-- context:end -->

## Connections
- [[dot-setHidden()]] - `references` [EXTRACTED]
- [[Viewport]] - `references` [EXTRACTED]
- [[look.test.ts]] - `imports` [EXTRACTED]
- [[look.ts]] - `contains` [EXTRACTED]
- [[viewport.ts]] - `imports` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_270