---
source_file: "apps/web/src/doc.ts"
type: "code"
community: "Community 74"
location: "L291"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# pointsLine()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[doc.ts]] · [apps/web/src/doc.ts:291](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/doc.ts:291)

```text
export function pointsLine(meta: Record<string, unknown>): string {
  const m = meta as { certified: number; bound_only: number; unknown: number; ended?: number; spacing: number; open: number; refilled: boolean; refilled_cells: number; cells: number; made: number; dropped: number; seconds: number };
  const all = m.certified + m.bound_only + m.unknown;
  return `${all} points ${mm(m.spacing, 4)} mm apart, ${m.certified} certified` +
    (m.ended ? `, ${m.ended} end at an edge of their face` : '') +
    (m.bound_only + m.unknown > 0 ? `, ${m.bound_only} bound only, ${m.unknown} unknown` : '') +
    (m.open > 0 ? `, ${m.open} cells left open` : '') +
    (m.refilled ? `; after the change ${m.refilled_cells} of ${m.cells} cells were filled again (${m.made} points made, ${m.dropped} dropped)` : '') +
    `; ${seconds(m.seconds)}`;
}
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `calls` [EXTRACTED]
- [[doc.test.ts]] - `imports` [EXTRACTED]
- [[doc.ts]] - `contains` [EXTRACTED]
- [[mm()_1]] - `calls` [EXTRACTED]
- [[seconds()_1]] - `calls` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74