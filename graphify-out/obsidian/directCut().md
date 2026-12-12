---
source_file: "apps/web/src/doc.ts"
type: "code"
community: "Community 74"
location: "L234"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# directCut()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[doc.ts]] · [apps/web/src/doc.ts:234](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/doc.ts:234)

```text
// The page's cut (a point of the plane, and a normal towards the side that is kept) as the engine
// takes it for a picture of plan A.
export const directCut = (cut: { point: Vec; normal: Vec } | null): DirectCut | undefined =>
  cut ? { normal: [0 - cut.normal[0], 0 - cut.normal[1], 0 - cut.normal[2]], offset: 0 - dot(cut.normal, cut.point) } : undefined;
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `calls` [EXTRACTED]
- [[doc.test.ts]] - `imports` [EXTRACTED]
- [[doc.ts]] - `contains` [EXTRACTED]
- [[dot()_6]] - `calls` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74