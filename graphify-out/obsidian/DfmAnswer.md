---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 74"
location: "L177"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# DfmAnswer

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[data.ts]] · [apps/web/src/data.ts:177](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts:177)

```text
export interface DfmAnswer {
  check: 'walls' | 'corners' | 'reach' | 'clearance'; note: string; spacing: number;
  // clearance
  relation?: string; status?: string; least?: number; most?: number; reached?: boolean; why?: string;
  // walls
  under?: number; points?: number; skipped?: number;
  thin?: { face: string; opposite: string; least: number; bound: number; status: string; at: Vec; points: number }[];
  // corners
  tool_radius?: number; refused?: number;
  corners?: { sharp: boolean; radius: number; status: string; fits: boolean; a: string; b: string | null; at: Vec; points: number }[];
  // reach
  rays?: number; unreached?: number;
  faces?: { face: string; points: number; reached: number; share: number; status: string }[];
}
```
<!-- context:end -->

## Connections
- [[Check]] - `references` [EXTRACTED]
- [[data.ts]] - `contains` [EXTRACTED]
- [[doc.test.ts]] - `imports` [EXTRACTED]
- [[doc.ts]] - `imports` [EXTRACTED]
- [[document.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74