---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 248"
location: "L154"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_248
---

# Curvature

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[data.ts]] · [apps/web/src/data.ts:154](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts:154)

```text
// The two curvatures of the surface at a point (fieldgeom/api/checks.h).
export interface Curvature {
  found: boolean; by: string; why: string; k1?: number; k2?: number; r1?: number | null; r2?: number | null;
  status?: string; face?: string; evaluations: number;
}
```
<!-- context:end -->

## Connections
- [[Spot_1]] - `references` [EXTRACTED]
- [[data.ts]] - `contains` [EXTRACTED]
- [[doc.test.ts]] - `imports` [EXTRACTED]
- [[doc.ts]] - `imports` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_248