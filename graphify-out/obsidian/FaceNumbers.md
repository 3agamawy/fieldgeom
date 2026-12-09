---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 74"
location: "L90"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# FaceNumbers

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[data.ts]] · [apps/web/src/data.ts:90](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts:90)

```text
// The numbers of a face of a file, in the model's frame and mm (apps/service/face.h).
export interface FaceNumbers {
  id: number; name: string; part: string; path: string; placed: boolean;
  surface: {
    kind: string; point?: Vec; normal?: Vec; axis?: { point: Vec; direction: Vec }; radius?: number;
    diameter?: number; half_angle?: number; half_angle_degrees?: number; radius_at_axis_point?: number;
    apex?: Vec; radii_at_ends?: number[]; centre?: Vec; major_radius?: number; minor_radius?: number;
    degrees?: number[]; counts?: number[]; rational?: boolean; direction?: Vec; curve?: string;
  };
  edges: { id: number; kind: string; length?: number; radius?: number; diameter?: number; radii?: number[]; measured_within?: number }[];
  neighbours: { id: number; surface: string }[];
}
```
<!-- context:end -->

## Connections
- [[Spot_1]] - `references` [EXTRACTED]
- [[data.ts]] - `contains` [EXTRACTED]
- [[look.ts]] - `imports` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74