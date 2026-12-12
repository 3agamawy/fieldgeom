---
source_file: "apps/web/src/data.ts"
type: "code"
community: "Community 248"
location: "L73"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_248
---

# Patch

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[data.ts]] · [apps/web/src/data.ts:73](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/data.ts:73)

```text
// A face as results number it: of an imported part, or of a node of a design.
export interface Patch {
  part?: string; part_index?: number; path: string; face?: number; id?: number; surface?: string;
  node?: number; kind?: string; name?: string; side?: string;
}
```
<!-- context:end -->

## Connections
- [[data.ts]] - `contains` [EXTRACTED]
- [[look.ts]] - `imports` [EXTRACTED]
- [[panels.tsx]] - `imports` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_248