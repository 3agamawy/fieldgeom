---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 248"
location: "L106"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_248
---

# Spot

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[workspace.tsx]] · [apps/web/src/workspace.tsx:106](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:106)

```text
// The engine's answer about one place.
interface Spot {
  sample: Sample; what: string; from?: Vec; certain: boolean; within?: number; numbers?: FaceNumbers;
  on?: number;  // the state of the model it was asked on
  record?: FaceRecord; curvature?: Curvature;
}
```
<!-- context:end -->

## Connections
- [[Curvature_1]] - `references` [EXTRACTED]
- [[FaceNumbers]] - `references` [EXTRACTED]
- [[FaceRecord]] - `references` [EXTRACTED]
- [[Sample_4]] - `references` [EXTRACTED]
- [[Vec]] - `references` [EXTRACTED]
- [[workspace.tsx]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_248