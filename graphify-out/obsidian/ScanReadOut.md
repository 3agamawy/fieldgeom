---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 74"
location: "L159"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# ScanReadOut

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[data.ts]] · [apps/web/src/data.ts:159](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts:159)

```text
// A scan read out by status, and how much of each face of the part it shows.
export interface ScanReadOut {
  samples: number;
  certified: { count: number; most_out: number; most_in: number; mean_size: number; widest_bound: number; worst: number | null };
  bound_only: { count: number; at_least: number; farthest: number | null };
  unknown: number;
  coverage: {
    note: string; spacing: number; reach: number; points: number; covered: number; flagged: number;
    faces: { face: string; points: number; covered: number; share: number; flagged: boolean }[];
  };
}
```
<!-- context:end -->

## Connections
- [[data.ts]] - `contains` [EXTRACTED]
- [[doc.test.ts]] - `imports` [EXTRACTED]
- [[doc.ts]] - `imports` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74