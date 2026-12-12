---
source_file: "apps/web/src/doc.ts"
type: "code"
community: "Community 74"
location: "L95"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# recordLines()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[doc.ts]] · [apps/web/src/doc.ts:95](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/doc.ts:95)

```text
// ---------------------------------------------------------------------------- the 64-bit record
export function recordLines(r: FaceRecord): string[] {
  const out = [`Record ${r.record}`, `node ${r.node}, face ${r.face}, placement ${r.placement}` +
    (r.path.length ? ` (through nodes ${r.path.join(', ')})` : ' (the part itself)')];
  if (r.feature) out.push(`Owned by ${r.feature.name || r.feature.kind}: ${r.feature.role} ${r.feature.number}`);
  return out;
}
```
<!-- context:end -->

## Connections
- [[Readout()_1]] - `calls` [EXTRACTED]
- [[doc.test.ts]] - `imports` [EXTRACTED]
- [[doc.ts]] - `contains` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74