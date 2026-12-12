---
source_file: "apps/web/src/look.ts"
type: "code"
community: "Community 252"
location: "L154"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# plane()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[look.ts]] · [apps/web/src/look.ts:154](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/look.ts:154)

```text
// The planes a cut along an axis uses: its own x and y are the two axes that follow.
export function plane(axis: number, at: number, box: [Vec, Vec], points: number) {
  const unit = (k: number): Vec => [0, 1, 2].map((i) => (i === k ? 1 : 0)) as Vec;
  const [lo, hi] = box;
  const size = hi.map((h, i) => h - lo[i]!);
  const pad = 0.15 * Math.max(...size);
  const u = (axis + 1) % 3;
  const v = (axis + 2) % 3;
  const width = size[u]! + 2 * pad;
  const height = size[v]! + 2 * pad;
  const step = Math.max(width, height) / (points - 1);
  const origin = lo.map((l, i) => (i === axis ? at : 0.5 * (l + hi[i]!))) as Vec;
  return {
    origin, u: unit(u), v: unit(v), width, height,
    nx: Math.max(2, Math.round(width / step) + 1), ny: Math.max(2, Math.round(height / step) + 1),
  };
}
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `calls` [EXTRACTED]
- [[look.test.ts]] - `imports` [EXTRACTED]
- [[look.ts]] - `contains` [EXTRACTED]
- [[unit()_7]] - `contains` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252