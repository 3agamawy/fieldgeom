---
source_file: "apps/web/src/look.ts"
type: "code"
community: "Community 252"
location: "L68"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# seamLine()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[look.ts]] · [apps/web/src/look.ts:68](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/look.ts:68)

```text
// A seam of the file (plans/VIEWER_FIXES.md, item 5): its edge, its faces and its gap, in mm to the
// nanometre, a smaller gap as a power of ten.
export function seamLine(s: Seam, part?: string): string {
  const [a, b] = s.faces;
  const faces = b !== undefined ? ` between faces #${a} and #${b}` : a !== undefined ? ` of face #${a}` : '';
  const gap = s.gap < 5e-10 ? s.gap.toExponential(1) : s.gap.toFixed(9).replace(/\.?0+$/, '');
  return `${part ? part + ': ' : ''}edge #${s.edge}${faces}: ${gap} mm`;
}
```
<!-- context:end -->

## Connections
- [[Report()_1]] - `calls` [EXTRACTED]
- [[look.test.ts]] - `imports` [EXTRACTED]
- [[look.ts]] - `contains` [EXTRACTED]
- [[panels.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252