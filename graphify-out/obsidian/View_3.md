---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 107"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# View

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[data.ts]] · [apps/web/src/data.ts:38](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts:38)

```text
export interface View {
  report: {
    file: { name: string; format: string; application_protocol?: string; complete: boolean };
    summary: {
      parts: number; solids: number; solids_closed: number; faces: number; edges: number;
      faces_not_exact: number; errors: number; warnings: number; infos: number;
      faces_by_kind: Record<string, number>;
      box_mm: { min: Vec; max: Vec; size: Vec } | null;
    };
    parts: {
      name: string; measured_tolerance_mm: number; stated_tolerance_mm: number | null;
      units: { length: string; length_to_mm: number; stated: boolean };
    }[];
    census: { type: string; count: number; treatment: string; kind?: string; reported: number }[];
    diagnostics: { items: Issue[] };
  };
  outline: { parts: OutlinePart[]; instances: Instance[]; instances_complete: boolean };
  field: {
    solid: boolean; design: boolean; box?: [Vec, Vec]; fingerprint?: Fingerprint;
    // The loosest seams of the file, loosest first: the edge and its faces as the file numbers
    // them, and the gap in mm.
    seams?: Seam[];
    diagnostics: Issue[];
  };
}
```
<!-- context:end -->

## Connections
- [[data.ts]] - `contains` [EXTRACTED]
- [[panels.tsx]] - `imports` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107