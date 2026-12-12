---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 248"
location: "L97"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_248
---

# FaceNumbers

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[data.ts]] · [apps/web/src/data.ts:97](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts:97)

```text
// The numbers of a face, in the model's frame and mm (apps/service/face.h): of a face of a file,
// or of a face of a basic shape of a design. The second has `shape`, and no `id`.
export interface FaceNumbers {
  id?: number; name: string; part?: string; path?: string; placed: boolean;
  // A face of a design: the shape that made it, with its sizes as the design states them.
  node?: number; kind?: string; side?: string;
  shape?: { kind: string; scale?: number; sizes: { what: string; value?: number; param?: string }[] };
  feature?: { name: string; kind: string; role: string; number: number; note: string };
  // The provenance record of the face (include/fieldgeom/core/patch_id.h): 16 hexadecimal digits.
  provenance?: { id: string; role: string; op_id: number; parent_a: number; parent_b: number };
  surface?: {
    kind: string; point?: Vec; normal?: Vec; axis?: { point: Vec; direction: Vec }; radius?: number;
    diameter?: number; half_angle?: number; half_angle_degrees?: number; radius_at_axis_point?: number;
    apex?: Vec; radii_at_ends?: number[]; centre?: Vec; major_radius?: number; minor_radius?: number;
    degrees?: number[]; counts?: number[]; rational?: boolean; direction?: Vec; curve?: string;
  };
  edges?: { id: number; kind: string; length?: number; radius?: number; diameter?: number; radii?: number[]; measured_within?: number }[];
  // A face of a file is named by its number there, a face of a design by its shape and side.
  neighbours?: { id?: number; surface: string; node?: number; name?: string; kind?: string; side?: string }[];
}
```
<!-- context:end -->

## Connections
- [[Spot_1]] - `references` [EXTRACTED]
- [[data.ts]] - `contains` [EXTRACTED]
- [[look.test.ts]] - `imports` [EXTRACTED]
- [[look.ts]] - `imports` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_248