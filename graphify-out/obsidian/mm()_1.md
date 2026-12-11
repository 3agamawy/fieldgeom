---
source_file: "apps/web/src/look.ts"
type: "code"
community: "Community 4"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_4
---

# mm()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[look.ts]] · [apps/web/src/look.ts:49](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/look.ts:49)

```text
// A length in mm: places as they come, at most `digits` behind the point, tiny ones as a power.
export function mm(v: number | null | undefined, digits = 6): string {
  if (v === null || v === undefined || !Number.isFinite(v)) return 'none';
  if (v !== 0 && Math.abs(v) < 0.5 * 10 ** -digits) return v.toExponential(1);
  return String(Number(v.toFixed(digits)));
}
```
<!-- context:end -->

## Connections
- [[Readout()_1]] - `calls` [EXTRACTED]
- [[Report()]] - `calls` [EXTRACTED]
- [[Workspace()]] - `calls` [EXTRACTED]
- [[faceLines()]] - `calls` [EXTRACTED]
- [[len()]] - `calls` [EXTRACTED]
- [[look.test.ts]] - `imports` [EXTRACTED]
- [[look.ts]] - `contains` [EXTRACTED]
- [[panels.tsx]] - `imports` [EXTRACTED]
- [[point()_2]] - `calls` [EXTRACTED]
- [[sizeLines()]] - `calls` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_4