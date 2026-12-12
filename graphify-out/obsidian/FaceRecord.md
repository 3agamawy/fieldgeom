---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 248"
location: "L148"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_248
---

# FaceRecord

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[data.ts]] · [apps/web/src/data.ts:148](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts:148)

```text
// The 64-bit record of a face, part by part.
export interface FaceRecord {
  record: string; node: number; face: number; placement: number; path: number[];
  feature: { id: number; name: string; kind: string; role: string; number: number } | null;
}
```
<!-- context:end -->

## Connections
- [[Spot_1]] - `references` [EXTRACTED]
- [[data.ts]] - `contains` [EXTRACTED]
- [[doc.ts]] - `imports` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_248