---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 74"
location: "L128"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# RoundEntry

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[data.ts]] · [apps/web/src/data.ts:128](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts:128)

```text
export interface RoundEntry {
  solid: number; index: number; kind: string; state: 'recognized' | 'ambiguous' | 'unsupported';
  reason: string; material: boolean; through: boolean; from: Vec; to: Vec; radius: number;
  radius_to: number; faces: number[]; of: number | null; now: RoundNow;
}
```
<!-- context:end -->

## Connections
- [[data.ts]] - `contains` [EXTRACTED]
- [[doc.test.ts]] - `imports` [EXTRACTED]
- [[doc.ts]] - `imports` [EXTRACTED]
- [[document.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74