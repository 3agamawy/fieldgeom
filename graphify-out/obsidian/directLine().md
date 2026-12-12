---
source_file: "apps/web/src/doc.ts"
type: "code"
community: "Community 74"
location: "L283"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# directLine()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[doc.ts]] · [apps/web/src/doc.ts:283](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/doc.ts:283)

```text
export function directLine(meta: Record<string, unknown>): string {
  const m = meta as { width: number; rows: number; certified: number; not_proven: number; open: number; on_cut?: number; seconds_cells: number; seconds_rays: number; skipped: number };
  const cut = m.on_cut ?? 0;
  const on = m.certified + m.not_proven + m.open + cut;
  return `${m.width} × ${m.rows} pixels, ${on} on the part` + (cut > 0 ? `, ${cut} of them on the cut` : '') +
    (m.not_proven + m.open > 0 ? `, ${m.not_proven} not proven, ${m.open} open` : ', all proven') +
    `, ${m.skipped} rays through empty space only; ${seconds(m.seconds_cells + m.seconds_rays)}`;
}
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `calls` [EXTRACTED]
- [[doc.test.ts]] - `imports` [EXTRACTED]
- [[doc.ts]] - `contains` [EXTRACTED]
- [[seconds()_1]] - `calls` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74