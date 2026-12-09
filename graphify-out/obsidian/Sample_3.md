---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 74"
location: "L71"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# Sample

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[data.ts]] · [apps/web/src/data.ts:71](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts:71)

```text
export interface Sample {
  point: Vec;
  value: number | null;
  error_bound: number | null;  // null: there is none
  status: 'certified' | 'bound-only' | 'unknown';
  side: string;
  gradient: (number | null)[];
  part?: string;
  part_index?: number;
  occurrence?: string;
  face?: { index: number; entity: number; type: string; surface: string; name: string };
  node?: { id: number; kind: string; name: string; face: number };
  feature?: { name: string; kind: string; role: string };
  closest?: Vec;
}
```
<!-- context:end -->

## Connections
- [[Spot_1]] - `references` [EXTRACTED]
- [[data.ts]] - `contains` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74